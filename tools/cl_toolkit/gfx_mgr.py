"""Texture, Tileset, Mosaic & Sprite Manager with GIMP round-trip workflow."""

import json
import math
import os
import shutil
import struct
import subprocess
import zlib
from PIL import Image, ImageDraw, ImageFont

from . import OVERRIDE_DIR, WORK_GFX_DIR, resolve_override_file
from .key_mgr import rebuild_key

FONT_PATH = os.path.join(OVERRIDE_DIR, "Lato-Bold.ttf")
GFX_EXTS = ("png", "bmp", "tis", "mos", "bam")


def _load_font(size):
    if os.path.exists(FONT_PATH):
        try:
            return ImageFont.truetype(FONT_PATH, size)
        except OSError:
            pass
    return ImageFont.load_default()


def _image_to_palette_bytes(img):
    pal_img = img.convert("RGB").convert("P", palette=Image.Palette.ADAPTIVE, colors=256)
    raw_pal = pal_img.getpalette() or []
    raw_pal = raw_pal + [0] * (768 - len(raw_pal))
    bgra = bytearray(1024)
    for i in range(256):
        r, g, b = raw_pal[i * 3 : i * 3 + 3]
        bgra[i * 4 : i * 4 + 4] = bytes((b, g, r, 0xFF))
    return bytes(bgra), pal_img.tobytes()


def _read_wed_grid(stem):
    wed_path = resolve_override_file(stem, exts=["wed"])
    if not wed_path:
        return None
    with open(wed_path, "rb") as f:
        data = f.read(56)
    if len(data) < 56 or data[:4] != b"WED ":
        return None
    _, _, _, _, ovl_off = struct.unpack("<4s4sIII", data[:20])
    with open(wed_path, "rb") as f:
        f.seek(ovl_off)
        w, h = struct.unpack("<HH", f.read(4))
    return w, h


def _decompress_ie_if_needed(raw):
    if raw[:8] in (b"MOSCV1  ", b"BAMCV1  "):
        return zlib.decompress(raw[12:])
    return raw


def list_graphics(kind=None):
    results = []
    for fname in sorted(os.listdir(OVERRIDE_DIR)):
        full = os.path.join(OVERRIDE_DIR, fname)
        if os.path.isdir(full):
            continue
        _, ext = os.path.splitext(fname)
        ext_l = ext.lower().lstrip(".")
        if ext_l not in GFX_EXTS:
            continue
        if kind and ext_l != kind.lower().lstrip("."):
            continue
        results.append((fname, ext_l.upper(), os.path.getsize(full)))
    return results


def inspect_graphic(name_or_path):
    path = resolve_override_file(name_or_path, exts=list(GFX_EXTS))
    if not path or not os.path.exists(path):
        raise FileNotFoundError(f"Graphic resource not found: {name_or_path}")
    fname = os.path.basename(path)
    stem, ext = os.path.splitext(fname)
    ext_l = ext.lower().lstrip(".")
    size_bytes = os.path.getsize(path)

    if ext_l in ("png", "bmp"):
        with Image.open(path) as im:
            return {
                "file": fname,
                "path": path,
                "format": ext_l.upper(),
                "bytes": size_bytes,
                "dimensions": f"{im.size[0]}x{im.size[1]}",
                "mode": im.mode,
            }

    with open(path, "rb") as f:
        raw = f.read()

    compressed = raw[:8] in (b"MOSCV1  ", b"BAMCV1  ")
    data = _decompress_ie_if_needed(raw)

    if ext_l == "tis":
        sig, ver, count, tile_len, hdr_off, dim = struct.unpack("<4s4sIIII", data[:24])
        wed = _read_wed_grid(stem)
        grid_info = f"{wed[0]}x{wed[1]} ({wed[0]*dim}x{wed[1]*dim} px)" if wed else f"{count} tiles"
        return {
            "file": fname,
            "path": path,
            "format": f"{sig.decode('ascii', 'replace').strip()} {ver.decode('ascii', 'replace').strip()}",
            "bytes": size_bytes,
            "tiles": count,
            "tile_size": f"{dim}x{dim}",
            "grid": grid_info,
        }

    if ext_l == "mos":
        sig, ver, w, h, cols, rows, blk, pal_off = struct.unpack("<4s4sHHHHII", data[:24])
        return {
            "file": fname,
            "path": path,
            "format": f"{'MOSC->' if compressed else ''}{sig.decode('ascii', 'replace').strip()} {ver.decode('ascii', 'replace').strip()}",
            "bytes": size_bytes,
            "dimensions": f"{w}x{h}",
            "blocks": f"{cols}x{rows} (blk={blk})",
        }

    if ext_l == "bam":
        sig, ver = data[:4], data[4:8]
        if ver == b"V1  ":
            fc, cc, trans_idx, foff, poff, fltoff = struct.unpack("<HBBI II", data[8:24])
            return {
                "file": fname,
                "path": path,
                "format": f"{'BAMC->' if compressed else ''}BAM V1",
                "bytes": size_bytes,
                "frames": fc,
                "cycles": cc,
                "transparent_index": trans_idx,
            }
        return {"file": fname, "path": path, "format": "BAM V2", "bytes": size_bytes}

    return {"file": fname, "path": path, "format": ext_l.upper(), "bytes": size_bytes}


def _decode_tis_to_image(tis_path):
    stem = os.path.splitext(os.path.basename(tis_path))[0]
    with open(tis_path, "rb") as f:
        data = f.read()
    sig, ver, count, tile_len, off, dim = struct.unpack("<4s4sIIII", data[:24])
    if sig != b"TIS ":
        raise ValueError(f"Unsupported TIS signature: {sig!r}")
    wed = _read_wed_grid(stem)
    if wed and wed[0] * wed[1] == count:
        cols, rows = wed
    else:
        cols = min(25, count) if count >= 25 else max(1, int(math.ceil(math.sqrt(count))))
        rows = int(math.ceil(count / cols))

    out = Image.new("RGB", (cols * dim, rows * dim), (0, 0, 0))
    for idx in range(count):
        base = off + idx * tile_len
        pal = data[base : base + 1024]
        pix = data[base + 1024 : base + 1024 + dim * dim]
        rgb_pal = []
        for p in range(256):
            b, g, r, _ = pal[p * 4 : p * 4 + 4]
            rgb_pal.extend((r, g, b))
        tile = Image.frombytes("P", (dim, dim), pix)
        tile.putpalette(rgb_pal)
        r, c = divmod(idx, cols)
        out.paste(tile.convert("RGB"), (c * dim, r * dim))
    return out, cols, rows, dim


def _decode_mos_to_image(mos_path):
    with open(mos_path, "rb") as f:
        data = _decompress_ie_if_needed(f.read())
    sig, ver, w, h, cols, rows, blk, pal_off = struct.unpack("<4s4sHHHHII", data[:24])
    if sig != b"MOS " or ver != b"V1  ":
        raise ValueError(f"Only MOS V1 export is supported (got {sig!r} {ver!r}).")
    out = Image.new("RGB", (w, h), (0, 0, 0))
    tbl_off = pal_off + cols * rows * 1024
    pix_base = tbl_off + cols * rows * 4
    for r in range(rows):
        bh = h % blk if (r == rows - 1 and h % blk != 0) else blk
        for c in range(cols):
            bw = w % blk if (c == cols - 1 and w % blk != 0) else blk
            p_off = pal_off + (r * cols + c) * 1024
            pal = data[p_off : p_off + 1024]
            (blk_off,) = struct.unpack("<I", data[tbl_off + (r * cols + c) * 4 : tbl_off + (r * cols + c) * 4 + 4])
            pix = data[pix_base + blk_off : pix_base + blk_off + bw * bh]
            rgb_pal = []
            for i in range(256):
                b, g, r_c, _ = pal[i * 4 : i * 4 + 4]
                rgb_pal.extend((r_c, g, b))
            blk_im = Image.frombytes("P", (bw, bh), pix)
            blk_im.putpalette(rgb_pal)
            out.paste(blk_im.convert("RGB"), (c * blk, r * blk))
    return out


def _decode_bam_to_spritesheet(bam_path):
    with open(bam_path, "rb") as f:
        data = _decompress_ie_if_needed(f.read())
    sig, ver = data[:4], data[4:8]
    if sig != b"BAM " or ver != b"V1  ":
        raise ValueError(f"Only BAM V1 export is supported (got {sig!r} {ver!r}).")
    fc, cc, trans_idx, foff, poff, fltoff = struct.unpack("<HBBIII", data[8:24])

    frames_meta = []
    for i in range(fc):
        w, h, cx, cy, data_loc = struct.unpack("<HHhhI", data[foff + i * 12 : foff + (i + 1) * 12])
        is_rle = (data_loc & 0x80000000) == 0
        offset = data_loc & 0x7FFFFFFF
        frames_meta.append({"w": w, "h": h, "cx": cx, "cy": cy, "rle": is_rle, "offset": offset})

    cycles_off = foff + fc * 12
    cycles = []
    for i in range(cc):
        cnt, first = struct.unpack("<HH", data[cycles_off + i * 4 : cycles_off + (i + 1) * 4])
        cycles.append({"count": cnt, "first": first})

    pal_raw = data[poff : poff + 1024]
    palette = []
    for i in range(256):
        b, g, r, a = pal_raw[i * 4 : i * 4 + 4]
        palette.append((r, g, b, 255 if a == 0 else a))

    decoded_frames = []
    max_w, max_h = 1, 1
    for fm in frames_meta:
        w, h = fm["w"], fm["h"]
        max_w = max(max_w, w)
        max_h = max(max_h, h)
        if w == 0 or h == 0:
            decoded_frames.append(Image.new("RGBA", (1, 1), (0, 0, 0, 0)))
            continue
        total = w * h
        pixels = bytearray()
        pos = fm["offset"]
        if fm["rle"]:
            while len(pixels) < total and pos < len(data):
                byte = data[pos]
                pos += 1
                if byte == trans_idx and pos < len(data):
                    run = data[pos] + 1
                    pos += 1
                    pixels.extend([trans_idx] * min(run, total - len(pixels)))
                else:
                    pixels.append(byte)
        else:
            pixels.extend(data[pos : pos + total])
        if len(pixels) < total:
            pixels.extend([trans_idx] * (total - len(pixels)))

        im = Image.new("RGBA", (w, h), (0, 0, 0, 0))
        px = im.load()
        for py in range(h):
            for px_i in range(w):
                idx = pixels[py * w + px_i]
                if idx == trans_idx:
                    px[px_i, py] = (0, 0, 0, 0)
                else:
                    px[px_i, py] = palette[idx]
        decoded_frames.append(im)

    cols = min(8, max(1, fc))
    rows = max(1, int(math.ceil(fc / cols)))
    sheet = Image.new("RGBA", (cols * max_w, rows * max_h), (0, 0, 0, 0))
    for i, fim in enumerate(decoded_frames):
        r, c = divmod(i, cols)
        sheet.paste(fim, (c * max_w, r * max_h))

    meta = {
        "cell_w": max_w,
        "cell_h": max_h,
        "cols": cols,
        "rows": rows,
        "trans_idx": trans_idx,
        "frames": [{"w": fm["w"], "h": fm["h"], "cx": fm["cx"], "cy": fm["cy"]} for fm in frames_meta],
        "cycles": cycles,
    }
    return sheet, meta


def export_to_png(name_or_path, out_path=None):
    """Export .tis/.mos/.bam (or copy .png/.bmp) to an editable PNG in work_gfx/."""
    path = resolve_override_file(name_or_path, exts=list(GFX_EXTS))
    if not path or not os.path.exists(path):
        raise FileNotFoundError(f"Graphic resource not found: {name_or_path}")
    fname = os.path.basename(path)
    stem, ext = os.path.splitext(fname)
    ext_l = ext.lower().lstrip(".")
    os.makedirs(WORK_GFX_DIR, exist_ok=True)

    if ext_l in ("png", "bmp"):
        dest = out_path or os.path.join(WORK_GFX_DIR, f"{stem}.png")
        with Image.open(path) as im:
            im.convert("RGBA").save(dest)
        return path, dest, None

    if ext_l == "tis":
        img, cols, rows, dim = _decode_tis_to_image(path)
        dest = out_path or os.path.join(WORK_GFX_DIR, f"{stem}_tis.png")
        img.save(dest)
        return path, dest, {"cols": cols, "rows": rows, "dim": dim}

    if ext_l == "mos":
        img = _decode_mos_to_image(path)
        dest = out_path or os.path.join(WORK_GFX_DIR, f"{stem}_mos.png")
        img.save(dest)
        return path, dest, {"size": img.size}

    if ext_l == "bam":
        sheet, meta = _decode_bam_to_spritesheet(path)
        dest = out_path or os.path.join(WORK_GFX_DIR, f"{stem}_bam.png")
        sheet.save(dest)
        meta_path = os.path.splitext(dest)[0] + ".json"
        with open(meta_path, "w", encoding="utf-8") as mf:
            json.dump(meta, mf, indent=2)
        return path, dest, meta

    raise ValueError(f"Unsupported format: {ext_l}")


def _write_tis_from_image(img, tis_path, dim=64):
    w, h = img.size
    cols = w // dim
    rows = h // dim
    if cols == 0 or rows == 0:
        raise ValueError(f"Image size {w}x{h} is smaller than a {dim}x{dim} tile.")
    tile_count = cols * rows
    with open(tis_path, "wb") as f:
        f.write(struct.pack("<4s4sIIII", b"TIS ", b"V1  ", tile_count, 5120, 24, dim))
        for r in range(rows):
            for c in range(cols):
                tile = img.crop((c * dim, r * dim, (c + 1) * dim, (r + 1) * dim))
                bgra, indices = _image_to_palette_bytes(tile)
                f.write(bgra)
                f.write(indices)


def _write_mos_from_image(img, mos_path, blk=64):
    w, h = img.size
    cols = int(math.ceil(w / blk))
    rows = int(math.ceil(h / blk))
    pals = []
    offs = []
    blocks = []
    cur = 0
    for r in range(rows):
        bh = h % blk if (r == rows - 1 and h % blk != 0) else blk
        for c in range(cols):
            bw = w % blk if (c == cols - 1 and w % blk != 0) else blk
            sub = img.crop((c * blk, r * blk, c * blk + bw, r * blk + bh))
            bgra, indices = _image_to_palette_bytes(sub)
            pals.append(bgra)
            offs.append(cur)
            blocks.append(indices)
            cur += len(indices)
    with open(mos_path, "wb") as f:
        f.write(struct.pack("<4s4sHHHHII", b"MOS ", b"V1  ", w, h, cols, rows, blk, 24))
        for p in pals:
            f.write(p)
        for o in offs:
            f.write(struct.pack("<I", o))
        for b in blocks:
            f.write(b)


def _write_bam_from_spritesheet(sheet_path, bam_path, meta_path=None):
    sheet = Image.open(sheet_path).convert("RGBA")
    if meta_path and os.path.exists(meta_path):
        with open(meta_path, "r", encoding="utf-8") as mf:
            meta = json.load(mf)
    else:
        w, h = sheet.size
        meta = {
            "cell_w": w,
            "cell_h": h,
            "cols": 1,
            "rows": 1,
            "trans_idx": 0,
            "frames": [{"w": w, "h": h, "cx": w // 2, "cy": h // 2}],
            "cycles": [{"count": 1, "first": 0}],
        }

    # Build a 256-color palette reserving index 0 as transparent green key
    opaque_rgb = Image.new("RGB", sheet.size, (0, 255, 0))
    opaque_rgb.paste(sheet.convert("RGB"), mask=sheet.split()[3])
    quant = opaque_rgb.convert("P", palette=Image.Palette.ADAPTIVE, colors=255)
    qpal = quant.getpalette() or []
    qpal = qpal + [0] * (768 - len(qpal))
    # Index 0 = transparent key (0, 255, 0), shift quantized indices +1
    palette_bgra = bytearray(1024)
    palette_bgra[0:4] = bytes((0, 255, 0, 0xFF))
    for i in range(255):
        r, g, b = qpal[i * 3 : i * 3 + 3]
        palette_bgra[(i + 1) * 4 : (i + 1) * 4 + 4] = bytes((b, g, r, 0xFF))

    cell_w, cell_h = meta["cell_w"], meta["cell_h"]
    cols = meta["cols"]
    frames = meta["frames"]
    cycles = meta["cycles"]

    fc = len(frames)
    cc = len(cycles)
    foff = 24
    cycles_off = foff + fc * 12
    poff = cycles_off + cc * 4
    fltoff = poff + 1024
    # Frame lookup table: identity mapping for all frames referenced
    flt_entries = list(range(fc))
    data_start = fltoff + len(flt_entries) * 2

    frame_blobs = []
    frame_headers = []
    cur_off = data_start
    for i, fm in enumerate(frames):
        r_idx, c_idx = divmod(i, cols)
        fw, fh = max(1, fm["w"]), max(1, fm["h"])
        x0, y0 = c_idx * cell_w, r_idx * cell_h
        crop_rgba = sheet.crop((x0, y0, x0 + fw, y0 + fh))
        crop_q = quant.crop((x0, y0, x0 + fw, y0 + fh))
        alpha_px = crop_rgba.split()[3].load()
        q_px = crop_q.load()

        raw_indices = bytearray(fw * fh)
        for py in range(fh):
            for px_i in range(fw):
                if alpha_px[px_i, py] < 128:
                    raw_indices[py * fw + px_i] = 0
                else:
                    raw_indices[py * fw + px_i] = min(255, q_px[px_i, py] + 1)

        # Store uncompressed (bit 31 set) for deterministic exact pixel encoding
        data_loc = cur_off | 0x80000000
        frame_headers.append(struct.pack("<HHhhI", fw, fh, fm["cx"], fm["cy"], data_loc))
        frame_blobs.append(bytes(raw_indices))
        cur_off += len(raw_indices)

    with open(bam_path, "wb") as f:
        f.write(struct.pack("<4s4sHBBIII", b"BAM ", b"V1  ", fc, cc, 0, foff, poff, fltoff))
        for fh_bytes in frame_headers:
            f.write(fh_bytes)
        for cyc in cycles:
            f.write(struct.pack("<HH", cyc["count"], cyc["first"]))
        f.write(palette_bgra)
        for idx in flt_entries:
            f.write(struct.pack("<H", idx))
        for fb in frame_blobs:
            f.write(fb)


def import_from_png(png_path, target_name, target_type=None):
    """Compile/import an edited PNG into game/override/ as .tis, .mos, .bam, .png, or .bmp."""
    if not os.path.exists(png_path):
        raise FileNotFoundError(f"Source PNG not found: {png_path}")

    stem, ext = os.path.splitext(os.path.basename(target_name))
    ext_l = (target_type or ext.lstrip(".") or "png").lower()
    stem_l = stem.lower()
    if len(stem_l.encode("ascii")) > 8:
        raise ValueError(f"Target ResRef '{stem_l}' exceeds 8 ASCII characters.")

    dest = os.path.join(OVERRIDE_DIR, f"{stem_l}.{ext_l}")
    with Image.open(png_path) as im:
        if ext_l == "tis":
            _write_tis_from_image(im, dest)
        elif ext_l == "mos":
            _write_mos_from_image(im, dest)
        elif ext_l == "bam":
            meta_path = os.path.splitext(png_path)[0] + ".json"
            _write_bam_from_spritesheet(png_path, dest, meta_path=meta_path)
        elif ext_l == "png":
            if os.path.abspath(png_path) != os.path.abspath(dest):
                im.convert("P", palette=Image.Palette.ADAPTIVE, colors=256).save(dest)
        elif ext_l == "bmp":
            im.convert("P", palette=Image.Palette.ADAPTIVE, colors=256).save(dest)
        else:
            raise ValueError(f"Unsupported import target format: {ext_l}")

    key_cnt, _ = rebuild_key()
    return dest, key_cnt


def _align_area_image(im):
    """Ensure area image dimensions are positive multiples of 64px (pad right/bottom if needed)."""
    w, h = im.size
    cols = max(1, math.ceil(w / 64))
    rows = max(1, math.ceil(h / 64))
    aligned_w, aligned_h = cols * 64, rows * 64
    rgb = im.convert("RGB")
    if (w, h) != (aligned_w, aligned_h):
        canvas = Image.new("RGB", (aligned_w, aligned_h), (18, 22, 28))
        canvas.paste(rgb, (0, 0))
        return canvas, cols, rows, True
    return rgb, cols, rows, False


def _resize_mask_bmp(stem, suffix, target_w, target_h, fill_idx, default_palette, border_zero=False):
    """Create or resize an area mask BMP (SR/LM/HT) preserving top-left data."""
    existing = resolve_override_file(f"{stem}{suffix}", exts=["bmp"])
    if existing and os.path.exists(existing):
        with Image.open(existing) as old_im:
            if old_im.size == (target_w, target_h):
                return existing
            old_p = old_im.convert("P") if old_im.mode != "P" else old_im.copy()
            pal = old_p.getpalette() or list(default_palette)
            if len(pal) < 768:
                pal = pal + [0] * (768 - len(pal))
            new_im = Image.new("P", (target_w, target_h), fill_idx)
            new_im.putpalette(pal[:768])
            cw = min(old_p.width, target_w)
            ch = min(old_p.height, target_h)
            new_im.paste(old_p.crop((0, 0, cw, ch)), (0, 0))
            dest = existing
    else:
        pal = list(default_palette) + [0] * max(0, 768 - len(default_palette))
        new_im = Image.new("P", (target_w, target_h), fill_idx)
        new_im.putpalette(pal[:768])
        dest = os.path.join(OVERRIDE_DIR, f"{stem.upper()}{suffix}.BMP")

    if border_zero and target_w >= 4 and target_h >= 4:
        px = new_im.load()
        for x in range(target_w):
            px[x, 0] = 0
            px[x, 1] = 0
            px[x, target_h - 2] = 0
            px[x, target_h - 1] = 0
        for y in range(target_h):
            px[0, y] = 0
            px[1, y] = 0
            px[target_w - 2, y] = 0
            px[target_w - 1, y] = 0

    new_im.save(dest)
    return dest


def _clamp_startpos_to_area(stem, world_w, world_h):
    """Ensure startpos.2da party coordinates stay inside the starting area's bounds."""
    from .blueprint_mgr import _parse_2da
    from .project_mgr import load_project, save_project

    is_start = False
    proj, ppath = None, None
    try:
        proj, ppath = load_project()
        if (proj.get("engine", {}).get("start_area") or "").strip().lower() == stem.lower():
            is_start = True
    except Exception:
        pass
    if not is_start:
        sa_p = resolve_override_file("startare", exts=["2da"])
        if sa_p and os.path.exists(sa_p):
            try:
                _, _, rows = _parse_2da(sa_p)
                sa_val = next((v[0] for r, v in rows if r == "START_AREA" and v), "")
                if sa_val.strip().lower() == stem.lower():
                    is_start = True
            except Exception:
                pass
    if not is_start:
        return

    sp_p = resolve_override_file("startpos", exts=["2da"])
    if not sp_p or not os.path.exists(sp_p):
        return
    try:
        _, _, rows = _parse_2da(sp_p)
        xs = [int(v) for v in next((v for r, v in rows if r == "START_XPOS"), [])]
        ys = [int(v) for r, v in next((v for r, v in rows if r == "START_YPOS"), [])]
        if not xs or not ys:
            return
        max_x = max(24, int(world_w) - 24)
        max_y = max(24, int(world_h) - 24)
        changed = any(x < 24 or x > max_x for x in xs) or any(y < 24 or y > max_y for y in ys)
        if not changed:
            return
        xs = [max(24, min(max_x, x)) for x in xs]
        ys = [max(24, min(max_y, y)) for y in ys]
        cols_hdr = "                    " + "".join(f"{i+1:<10d}" for i in range(len(xs)))
        x_row = "START_XPOS          " + "".join(f"{x:<10d}" for x in xs)
        y_row = "START_YPOS          " + "".join(f"{y:<10d}" for y in ys)
        with open(sp_p, "w", encoding="ascii") as f:
            f.write(f"2DA V1.0\n0\n{cols_hdr}\n{x_row}\n{y_row}\n")
        if proj is not None and ppath:
            proj.setdefault("engine", {})["start_x"] = int(xs[0])
            proj.setdefault("engine", {})["start_y"] = int(ys[0])
            save_project(proj, ppath)
    except Exception:
        pass


def sync_area_graphics(area_name):
    """Sync <area>.png -> <area>.tis, <area>.mos, <area>.wed, and SR/LM/HT masks, then rebuild chitin.key."""
    from .project_mgr import _make_blank_wed_bytes

    stem = os.path.splitext(os.path.basename(area_name))[0].lower()
    png_path = resolve_override_file(stem, exts=["png"])
    if not png_path:
        raise FileNotFoundError(f"Area PNG not found in override: {stem}.png")
    with Image.open(png_path) as raw_im:
        im, cols, rows, was_padded = _align_area_image(raw_im)
    if was_padded:
        im.save(png_path)

    world_w, world_h = cols * 64, rows * 64
    tis_path = resolve_override_file(stem, exts=["tis"]) or os.path.join(OVERRIDE_DIR, f"{stem}.tis")
    mos_path = resolve_override_file(stem, exts=["mos"]) or os.path.join(OVERRIDE_DIR, f"{stem}.mos")
    _write_tis_from_image(im, tis_path)
    minimap = im.resize((150, 108), Image.Resampling.BILINEAR)
    _write_mos_from_image(minimap, mos_path)

    cur_grid = _read_wed_grid(stem)
    wed_path = resolve_override_file(stem, exts=["wed"]) or os.path.join(OVERRIDE_DIR, f"{stem.upper()}.WED")
    if cur_grid != (cols, rows):
        with open(wed_path, "wb") as f:
            f.write(_make_blank_wed_bytes(stem, cols, rows))

    sr_w = max(1, world_w // 16)
    sr_h = max(1, world_h // 12)
    pal_sr = [40, 40, 40, 80, 190, 120] + [0] * 762
    pal_lm = [235, 235, 240] + [180, 180, 195] * 255
    pal_ht = [128, 128, 128] * 256
    _resize_mask_bmp(stem, "SR", sr_w, sr_h, 1, pal_sr, border_zero=True)
    _resize_mask_bmp(stem, "LM", sr_w, sr_h, 0, pal_lm, border_zero=False)
    _resize_mask_bmp(stem, "HT", sr_w, sr_h, 0, pal_ht, border_zero=False)
    _clamp_startpos_to_area(stem, world_w, world_h)

    key_cnt, _ = rebuild_key()
    return png_path, tis_path, mos_path, key_cnt


def resize_area_background(area_name, cols, rows, mode="pad"):
    """Resize an existing area's background PNG, WED, TIS, MOS, and masks to cols x rows 64px tiles."""
    stem = os.path.splitext(os.path.basename(area_name))[0].lower()
    cols = max(1, int(cols))
    rows = max(1, int(rows))
    new_w, new_h = cols * 64, rows * 64

    png_path = resolve_override_file(stem, exts=["png"])
    if png_path and os.path.exists(png_path):
        with Image.open(png_path) as raw_im:
            src_im = raw_im.convert("RGB")
    else:
        tis_path = resolve_override_file(stem, exts=["tis"])
        if not tis_path:
            raise FileNotFoundError(f"Area background not found: {stem}.png / {stem}.tis")
        src_im = _decode_tis_to_image(tis_path).convert("RGB")
        png_path = os.path.join(OVERRIDE_DIR, f"{stem}.png")

    if mode == "scale":
        out_im = src_im.resize((new_w, new_h), Image.Resampling.LANCZOS)
    else:
        out_im = Image.new("RGB", (new_w, new_h), (18, 22, 28))
        cw = min(src_im.width, new_w)
        ch = min(src_im.height, new_h)
        out_im.paste(src_im.crop((0, 0, cw, ch)), (0, 0))

    out_im.save(png_path)
    return sync_area_graphics(stem)


def import_area_background(area_name, src_path, target_cols=None, target_rows=None):
    """Import an external image as an existing area's background and sync WED/TIS/MOS/masks."""
    if not os.path.exists(src_path):
        raise FileNotFoundError(f"Source image not found: {src_path}")
    stem = os.path.splitext(os.path.basename(area_name))[0].lower()
    png_path = resolve_override_file(stem, exts=["png"]) or os.path.join(OVERRIDE_DIR, f"{stem}.png")

    with Image.open(src_path) as raw_im:
        rgb = raw_im.convert("RGB")
        if target_cols is not None and target_rows is not None and int(target_cols) > 0 and int(target_rows) > 0:
            tw = int(target_cols) * 64
            th = int(target_rows) * 64
            out_im = rgb.resize((tw, th), Image.Resampling.LANCZOS)
        else:
            out_im, _, _, _ = _align_area_image(rgb)
        out_im.save(png_path)

    return sync_area_graphics(stem)


def open_in_gimp(asset_name, no_wait=False, no_sync=False, batch=None, dry_run=False):
    """Open an asset in GIMP (auto-exporting .tis/.mos/.bam to PNG and re-importing on close)."""
    gimp_bin = shutil.which("gimp")
    if not gimp_bin:
        raise RuntimeError("GIMP binary (/usr/bin/gimp) not found in PATH.")

    path = resolve_override_file(asset_name, exts=list(GFX_EXTS))
    if not path:
        raise FileNotFoundError(f"Graphic asset not found in game/override/: {asset_name}")

    fname = os.path.basename(path)
    stem, ext = os.path.splitext(fname)
    ext_l = ext.lower().lstrip(".")

    needs_reimport = ext_l in ("tis", "mos", "bam")
    if needs_reimport:
        _, edit_path, _ = export_to_png(path)
    else:
        edit_path = path

    if batch:
        cmd = [gimp_bin, "-i", "-b", batch, "-b", "(gimp-quit 0)"]
    else:
        cmd = [gimp_bin, edit_path]

    if dry_run:
        return {"cmd": cmd, "source": path, "edit_file": edit_path, "reimport": needs_reimport, "synced": []}

    mtime_before = os.path.getmtime(edit_path)
    if no_wait and not batch:
        subprocess.Popen(cmd, start_new_session=True)
        return {"cmd": cmd, "source": path, "edit_file": edit_path, "reimport": needs_reimport, "synced": []}

    subprocess.run(cmd, check=False)
    synced = []
    if not no_sync and os.path.exists(edit_path) and os.path.getmtime(edit_path) != mtime_before:
        if needs_reimport:
            dest, key_cnt = import_from_png(edit_path, fname, target_type=ext_l)
            synced.append(f"{dest} (chitin.key={key_cnt})")
        elif ext_l == "png" and resolve_override_file(stem, exts=["tis"]):
            _, tis_p, mos_p, key_cnt = sync_area_graphics(stem)
            synced.extend([tis_p, mos_p, f"chitin.key={key_cnt}"])
        else:
            key_cnt, _ = rebuild_key()
            synced.append(f"chitin.key={key_cnt}")

    return {"cmd": cmd, "source": path, "edit_file": edit_path, "reimport": needs_reimport, "synced": synced}


def create_template_graphic(name, kind="ui", size=None, launch_gimp=False):
    """Create a labeled programmer placeholder graphic in game/override/ and update chitin.key."""
    stem = os.path.splitext(os.path.basename(name))[0].lower()
    if len(stem.encode("ascii")) > 8:
        raise ValueError(f"Asset ResRef '{stem}' must be <= 8 ASCII characters.")

    defaults = {
        "portrait": (210, 330),
        "ui": (480, 240),
        "dialog_view": (600, 130),
        "title": (800, 600),
        "tileset": (1280, 960),
        "sprite": (128, 64),
    }
    if size:
        w_s, h_s = size.lower().split("x", 1)
        w, h = int(w_s), int(h_s)
    else:
        w, h = defaults.get(kind, (256, 256))

    img = Image.new("RGB", (w, h), (18, 22, 30))
    d = ImageDraw.Draw(img)
    font = _load_font(14)
    for x in range(0, w, 32):
        d.line([(x, 0), (x, h)], fill=(30, 38, 50), width=1)
    for y in range(0, h, 32):
        d.line([(0, y), (w, y)], fill=(30, 38, 50), width=1)
    d.rectangle([2, 2, w - 3, h - 3], outline=(100, 195, 240), width=2)
    d.line([(2, 2), (w - 3, h - 3)], fill=(65, 110, 145), width=1)
    d.line([(w - 3, 2), (2, h - 3)], fill=(65, 110, 145), width=1)
    d.text((12, 10), f"[DEV PLACEHOLDER: {stem.upper()} ({kind.upper()})]", fill=(185, 235, 255), font=font)
    d.text((12, 30), f"SIZE: {w}x{h} px", fill=(235, 210, 130), font=font)

    if kind == "tileset":
        dest = os.path.join(OVERRIDE_DIR, f"{stem}.tis")
        _write_tis_from_image(img, dest)
        png_dest = os.path.join(OVERRIDE_DIR, f"{stem}.png")
        img.convert("P", palette=Image.Palette.ADAPTIVE, colors=256).save(png_dest)
    elif kind == "sprite":
        dest = os.path.join(OVERRIDE_DIR, f"{stem}.bam")
        tmp_png = os.path.join(WORK_GFX_DIR, f"{stem}_new.png")
        os.makedirs(WORK_GFX_DIR, exist_ok=True)
        img.convert("RGBA").save(tmp_png)
        _write_bam_from_spritesheet(tmp_png, dest)
    else:
        dest = os.path.join(OVERRIDE_DIR, f"{stem}.png")
        img.convert("P", palette=Image.Palette.ADAPTIVE, colors=256).save(dest)

    key_cnt, _ = rebuild_key()
    if launch_gimp:
        open_in_gimp(os.path.basename(dest))
    return dest, key_cnt


def read_palette_preview(path):
    """Return up to 64 dominant hex RGB colors from a PNG/BMP asset for palette inspection."""
    if not path or not os.path.exists(path):
        return []
    with Image.open(path) as im:
        pal = im.convert("RGB").convert("P", palette=Image.Palette.ADAPTIVE, colors=32).getpalette() or []
    colors = []
    for i in range(0, min(len(pal), 96), 3):
        colors.append(f"#{pal[i]:02X}{pal[i+1]:02X}{pal[i+2]:02X}")
    return colors


def list_audio_and_ui():
    """List audio (.wav/.ogg/.mus) and CHU layout resources across game directories."""
    out = []
    for fn in sorted(os.listdir(OVERRIDE_DIR)):
        ext = os.path.splitext(fn)[1].lower().lstrip(".")
        if ext in ("wav", "ogg", "chu", "mus"):
            out.append({"file": fn, "ext": ext.upper(), "bytes": os.path.getsize(os.path.join(OVERRIDE_DIR, fn))})
    return out
