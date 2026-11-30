"""AREA V1.0 Full Object Editor (All 8 Categories), Walkmesh/Lightmap/Heightmap Paint & ASCII Map."""

import os
import struct
from PIL import Image

from . import OVERRIDE_DIR, resolve_override_file
from .blueprint_mgr import _parse_2da
from .key_mgr import rebuild_key
from .tlk_mgr import add_string, get_string

# Standard 17 ARE V1.0 section records: (key, offset_hdr, count_hdr, count_fmt, rec_size)
ARE_SECTIONS = [
    ("actors", 0x54, 0x58, "<IH", 272),      # off@0x54 (I), cnt@0x58 (H)
    ("regions", 0x5C, 0x5A, "<HI", 196),     # cnt@0x5A (H), off@0x5C (I)
    ("spawns", 0x60, 0x64, "<II", 200),      # off@0x60 (I), cnt@0x64 (I)
    ("entrances", 0x68, 0x6C, "<II", 104),   # off@0x68 (I), cnt@0x6C (I)
    ("containers", 0x70, 0x74, "<IH", 192),  # off@0x70 (I), cnt@0x74 (H)
    ("items", 0x78, 0x76, "<HI", 20),        # cnt@0x76 (H), off@0x78 (I)
    ("vertices", 0x7C, 0x80, "<IH", 4),      # off@0x7C (I), cnt@0x80 (H)
    ("ambients", 0x84, 0x82, "<HI", 212),    # cnt@0x82 (H), off@0x84 (I)
    ("variables", 0x88, 0x8C, "<II", 84),    # off@0x88 (I), cnt@0x8C (I)
    ("doors", 0xA8, 0xA4, "<II", 200),       # cnt@0xA4 (I), off@0xA8 (I)
    ("animations", 0xB0, 0xAC, "<II", 76),   # cnt@0xAC (I), off@0xB0 (I)
    ("tiles", 0xB8, 0xB4, "<II", 108),       # cnt@0xB4 (I), off@0xB8 (I)
    ("songs", 0xBC, None, "<I", 144),        # off@0xBC (I) (fixed 144B if != 0)
    ("rest", 0xC0, None, "<I", 228),         # off@0xC0 (I) (fixed 228B if != 0)
    ("notes", 0xC4, 0xC8, "<II", 52),        # off@0xC4 (I), cnt@0xC8 (I)
    ("traps", 0xCC, 0xD0, "<II", 28),        # off@0xCC (I), cnt@0xD0 (I)
]


def _read_str(buf, off, length):
    return buf[off : off + length].split(b"\x00", 1)[0].decode("ascii", errors="replace")


def _write_str(buf, off, length, val):
    raw = (val or "").encode("ascii", errors="ignore")[:length]
    buf[off : off + length] = raw + b"\x00" * (length - len(raw))


def _unpack_sections(buf):
    """Extract all ARE V1.0 section blobs safely including embedded CRE blobs & explored bitmap."""
    sec = {}
    for key, off_h, cnt_h, fmt, rec_sz in ARE_SECTIONS:
        if key in ("songs", "rest"):
            off = struct.unpack("<I", buf[off_h : off_h + 4])[0]
            sec[key] = bytearray(buf[off : off + rec_sz]) if off and off + rec_sz <= len(buf) else bytearray()
        elif off_h < cnt_h:
            off, cnt = struct.unpack(fmt, buf[off_h : off_h + 8] if fmt == "<II" else buf[off_h : off_h + 6])
            sec[key] = bytearray(buf[off : off + cnt * rec_sz]) if cnt else bytearray()
        else:
            cnt, off = struct.unpack(fmt, buf[cnt_h : cnt_h + 8] if fmt == "<II" else buf[cnt_h : cnt_h + 6])
            sec[key] = bytearray(buf[off : off + cnt * rec_sz]) if cnt else bytearray()

    # Preserve embedded actor CRE blobs
    embedded_cres = []
    act_blob = sec["actors"]
    for i in range(len(act_blob) // 272):
        b = i * 272
        cre_off, cre_sz = struct.unpack("<II", act_blob[b + 0x88 : b + 0x90])
        if cre_off and cre_sz and cre_off + cre_sz <= len(buf):
            embedded_cres.append((i, bytearray(buf[cre_off : cre_off + cre_sz])))
        else:
            embedded_cres.append((i, bytearray()))
    sec["_actor_cres"] = embedded_cres

    exp_sz, exp_off = struct.unpack("<II", buf[0x9C:0xA4])
    sec["explored"] = bytearray(buf[exp_off : exp_off + exp_sz]) if exp_sz and exp_off + exp_sz <= len(buf) else bytearray()
    return sec


def _repack_are(hdr_buf, sec):
    """Repack 284-byte ARE V1.0 header + all modified section blobs with exact recalculated offsets."""
    hdr = bytearray(hdr_buf[:284])
    body = bytearray()
    base_off = 284

    def _put(blob):
        off = base_off + len(body)
        body.extend(blob)
        return off

    # Ordered packing matching Infinity Engine convention
    act_off = _put(sec["actors"])
    act_cnt = len(sec["actors"]) // 272
    struct.pack_into("<IH", hdr, 0x54, act_off, act_cnt)

    reg_cnt = len(sec["regions"]) // 196
    reg_off = _put(sec["regions"])
    struct.pack_into("<HI", hdr, 0x5A, reg_cnt, reg_off)

    sp_cnt = len(sec["spawns"]) // 200
    sp_off = _put(sec["spawns"])
    struct.pack_into("<II", hdr, 0x60, sp_off, sp_cnt)

    ent_cnt = len(sec["entrances"]) // 104
    ent_off = _put(sec["entrances"])
    struct.pack_into("<II", hdr, 0x68, ent_off, ent_cnt)

    cont_cnt = len(sec["containers"]) // 192
    cont_off = _put(sec["containers"])
    struct.pack_into("<IH", hdr, 0x70, cont_off, cont_cnt)

    itm_cnt = len(sec["items"]) // 20
    itm_off = _put(sec["items"])
    struct.pack_into("<HI", hdr, 0x76, itm_cnt, itm_off)

    v_cnt = len(sec["vertices"]) // 4
    v_off = _put(sec["vertices"])
    struct.pack_into("<IH", hdr, 0x7C, v_off, v_cnt)

    amb_cnt = len(sec["ambients"]) // 212
    amb_off = _put(sec["ambients"])
    struct.pack_into("<HI", hdr, 0x82, amb_cnt, amb_off)

    var_cnt = len(sec["variables"]) // 84
    var_off = _put(sec["variables"])
    struct.pack_into("<II", hdr, 0x88, var_off, var_cnt)

    exp_off = _put(sec["explored"])
    struct.pack_into("<II", hdr, 0x9C, len(sec["explored"]), exp_off)

    door_cnt = len(sec["doors"]) // 200
    door_off = _put(sec["doors"])
    struct.pack_into("<II", hdr, 0xA4, door_cnt, door_off)

    anim_cnt = len(sec["animations"]) // 76
    anim_off = _put(sec["animations"])
    struct.pack_into("<II", hdr, 0xAC, anim_cnt, anim_off)

    tile_cnt = len(sec["tiles"]) // 108
    tile_off = _put(sec["tiles"])
    struct.pack_into("<II", hdr, 0xB4, tile_cnt, tile_off)

    song_off = _put(sec["songs"]) if sec["songs"] else base_off + len(body)
    struct.pack_into("<I", hdr, 0xBC, song_off)

    rest_off = _put(sec["rest"]) if sec["rest"] else base_off + len(body)
    struct.pack_into("<I", hdr, 0xC0, rest_off)

    note_cnt = len(sec["notes"]) // 52
    note_off = _put(sec["notes"])
    struct.pack_into("<II", hdr, 0xC4, note_off, note_cnt)

    trap_cnt = len(sec["traps"]) // 28
    trap_off = _put(sec["traps"])
    struct.pack_into("<II", hdr, 0xCC, trap_off, trap_cnt)

    # Append embedded actor CREs and patch actor creOffset inside packed body
    for idx, cre_blob in sec.get("_actor_cres", []):
        if idx < act_cnt and cre_blob:
            c_off = _put(cre_blob)
            b = (act_off - base_off) + idx * 272
            struct.pack_into("<II", body, b + 0x88, c_off, len(cre_blob))

    return bytes(hdr) + bytes(body)


def list_areas():
    return sorted(f for f in os.listdir(OVERRIDE_DIR) if f.lower().endswith(".are"))


def read_area(are_name):
    are_path = resolve_override_file(are_name, exts=["are"])
    if not are_path:
        raise FileNotFoundError(f"Area file not found: {are_name}")
    with open(are_path, "rb") as f:
        d = f.read()
    if d[:8] != b"AREAV1.0":
        raise ValueError(f"Unsupported ARE version in {are_path}: {d[:8]!r}")

    wed = _read_str(d, 0x08, 8)
    area_flags = struct.unpack("<I", d[0x14:0x18])[0]
    area_script = _read_str(d, 0x94, 8)
    sec = _unpack_sections(d)

    # 1. Actors (272B)
    actors = []
    ab = sec["actors"]
    for i in range(len(ab) // 272):
        base = i * 272
        actors.append({
            "index": i,
            "name": _read_str(ab, base, 32),
            "x": struct.unpack("<H", ab[base + 0x20 : base + 0x22])[0],
            "y": struct.unpack("<H", ab[base + 0x22 : base + 0x24])[0],
            "flags": struct.unpack("<I", ab[base + 0x28 : base + 0x2C])[0],
            "orientation": struct.unpack("<I", ab[base + 0x34 : base + 0x38])[0],
            "schedule": struct.unpack("<I", ab[base + 0x40 : base + 0x44])[0],
            "dialog": _read_str(ab, base + 0x48, 8),
            "script_override": _read_str(ab, base + 0x50, 8),
            "script_general": _read_str(ab, base + 0x58, 8),
            "script_class": _read_str(ab, base + 0x60, 8),
            "script_race": _read_str(ab, base + 0x68, 8),
            "script_default": _read_str(ab, base + 0x70, 8),
            "script_specifics": _read_str(ab, base + 0x78, 8),
            "cre": _read_str(ab, base + 0x80, 8),
        })

    # 2. Regions / Triggers (196B)
    regions = []
    rb = sec["regions"]
    for i in range(len(rb) // 196):
        base = i * 196
        rname = _read_str(rb, base, 32)
        rtype, x0, y0, x1, y1, vcnt, vfirst, trig_val, cursor = struct.unpack("<HHHHHHIII", rb[base + 0x20 : base + 0x38])
        dest = _read_str(rb, base + 0x38, 8)
        entrance = _read_str(rb, base + 0x40, 32)
        rflags, iref, trap_det, trap_rem, trapped, detected = struct.unpack("<IIHHHH", rb[base + 0x60 : base + 0x70])
        key_res = _read_str(rb, base + 0x74, 8)
        rscript = _read_str(rb, base + 0x7C, 8)
        info_txt = get_string(iref) if iref and iref != 0xFFFFFFFF else ""
        regions.append({
            "index": i,
            "name": rname,
            "type_id": rtype,
            "type": {0: "Proximity", 1: "InfoPoint", 2: "Travel"}.get(rtype, str(rtype)),
            "cx": (x0 + x1) // 2,
            "cy": (y0 + y1) // 2,
            "x": (x0 + x1) // 2,
            "y": (y0 + y1) // 2,
            "bbox": [x0, y0, x1, y1],
            "cursor": cursor,
            "dest": dest,
            "entrance": entrance,
            "flags": rflags,
            "info_ref": iref,
            "info_text": info_txt or "",
            "trap_detect": trap_det,
            "trap_disarm": trap_rem,
            "trapped": bool(trapped),
            "key": key_res,
            "script": rscript,
        })

    # 3. Spawn Points (200B)
    spawns = []
    sb = sec["spawns"]
    for i in range(len(sb) // 200):
        base = i * 200
        sname = _read_str(sb, base, 32)
        sx, sy = struct.unpack("<HH", sb[base + 0x20 : base + 0x24])
        cres = [_read_str(sb, base + 0x24 + j * 8, 8) for j in range(10)]
        ccnt, diff, freq, meth = struct.unpack("<HHHH", sb[base + 0x74 : base + 0x7C])
        cres = [c for c in cres[:ccnt] if c]
        s_max, s_en = struct.unpack("<HH", sb[base + 0x84 : base + 0x88])
        spawns.append({
            "index": i,
            "name": sname,
            "x": sx,
            "y": sy,
            "creatures": cres,
            "difficulty": diff,
            "frequency": freq,
            "max_creatures": s_max,
            "enabled": bool(s_en),
        })

    # 4. Entrances (104B)
    entrances = []
    eb = sec["entrances"]
    for i in range(len(eb) // 104):
        base = i * 104
        ename = _read_str(eb, base, 32)
        ex, ey, eface = struct.unpack("<HHH", eb[base + 0x20 : base + 0x26])
        entrances.append({"index": i, "name": ename, "x": ex, "y": ey, "face": eface})

    # 5. Containers (192B) + Embedded Items (20B)
    containers = []
    cb = sec["containers"]
    ib = sec["items"]
    for i in range(len(cb) // 192):
        base = i * 192
        cname = _read_str(cb, base, 32)
        cx, cy, ctype, lock_diff = struct.unpack("<HHHH", cb[base + 0x20 : base + 0x28])
        cflags, tdet, trem, trapped, tdetf, lx, ly = struct.unpack("<IHHHHHH", cb[base + 0x28 : base + 0x38])
        x0, y0, x1, y1, itm_idx, itm_cnt = struct.unpack("<HHHHII", cb[base + 0x38 : base + 0x48])
        cscript = _read_str(cb, base + 0x48, 8)
        ckey = _read_str(cb, base + 0x78, 8)
        citems = []
        for j in range(itm_cnt):
            p = (itm_idx + j) * 20
            if p + 20 <= len(ib):
                ires = _read_str(ib, p, 8)
                exp, ch1, ch2, ch3, iflags = struct.unpack("<HHHHI", ib[p + 8 : p + 20])
                citems.append({"resref": ires, "charges": ch1, "flags": iflags})
        containers.append({
            "index": i,
            "name": cname,
            "x": cx,
            "y": cy,
            "type_id": ctype,
            "lock_diff": lock_diff,
            "locked": bool(cflags & 1),
            "flags": cflags,
            "trap_detect": tdet,
            "trap_disarm": trem,
            "trapped": bool(trapped),
            "bbox": [x0, y0, x1, y1],
            "script": cscript,
            "key": ckey,
            "items": citems,
        })

    # 6. Doors (200B)
    doors = []
    db = sec["doors"]
    for i in range(len(db) // 200):
        base = i * 200
        dname = _read_str(db, base, 32)
        did = _read_str(db, base + 0x20, 8)
        dflags = struct.unpack("<I", db[base + 0x28 : base + 0x2C])[0]
        ox0, oy0, ox1, oy1, cx0, cy0, cx1, cy1 = struct.unpack("<HHHHHHHH", db[base + 0x38 : base + 0x48])
        dsnd_open = _read_str(db, base + 0x58, 8)
        dsnd_close = _read_str(db, base + 0x60, 8)
        dkey = _read_str(db, base + 0x78, 8)
        dscript = _read_str(db, base + 0x80, 8)
        disc_diff, lock_diff = struct.unpack("<II", db[base + 0x88 : base + 0x90])
        dx = (cx0 + cx1) // 2 if cx1 > cx0 else (ox0 + ox1) // 2
        dy = (cy0 + cy1) // 2 if cy1 > cy0 else (oy0 + oy1) // 2
        doors.append({
            "index": i,
            "name": dname,
            "door_id": did,
            "x": dx,
            "y": dy,
            "flags": dflags,
            "locked": bool(dflags & 2),
            "bbox": [cx0, cy0, cx1, cy1],
            "open_sound": dsnd_open,
            "close_sound": dsnd_close,
            "key": dkey,
            "script": dscript,
            "lock_diff": lock_diff,
        })

    # 7. Ambients (212B) & Animations (76B)
    ambients = []
    amb_b = sec["ambients"]
    for i in range(len(amb_b) // 212):
        base = i * 212
        aname = _read_str(amb_b, base, 32)
        ax, ay, rad = struct.unpack("<HHH", amb_b[base + 0x20 : base + 0x26])
        vol = struct.unpack("<H", amb_b[base + 0x2E : base + 0x30])[0]
        scnt = struct.unpack("<H", amb_b[base + 0x80 : base + 0x82])[0]
        wavs = [_read_str(amb_b, base + 0x30 + j * 8, 8) for j in range(min(scnt, 10))]
        aflags = struct.unpack("<I", amb_b[base + 0x90 : base + 0x94])[0]
        ambients.append({
            "index": i,
            "name": aname,
            "x": ax,
            "y": ay,
            "radius": rad,
            "volume": vol,
            "wav": wavs[0] if wavs else "",
            "sounds": wavs,
            "flags": aflags,
        })

    animations = []
    an_b = sec["animations"]
    for i in range(len(an_b) // 76):
        base = i * 76
        an_name = _read_str(an_b, base, 32)
        ax, ay = struct.unpack("<HH", an_b[base + 0x20 : base + 0x24])
        bam = _read_str(an_b, base + 0x28, 8)
        seq, frm = struct.unpack("<HH", an_b[base + 0x30 : base + 0x34])
        animations.append({"index": i, "name": an_name, "x": ax, "y": ay, "bam": bam, "seq": seq, "frame": frm})

    # 8. Automap Notes (52B)
    notes = []
    nb = sec["notes"]
    for i in range(len(nb) // 52):
        base = i * 52
        nx, ny, sref, loc, col = struct.unpack("<HHIHH", nb[base : base + 12])
        ntxt = get_string(sref) or f"Note #{sref}"
        notes.append({"index": i, "name": ntxt[:32], "x": nx, "y": ny, "strref": sref, "text": ntxt, "color": col})

    return {
        "file": os.path.basename(are_path),
        "path": are_path,
        "wed": wed,
        "area_flags": area_flags,
        "script": area_script,
        "actors": actors,
        "regions": regions,
        "spawns": spawns,
        "entrances": entrances,
        "containers": containers,
        "doors": doors,
        "ambients": ambients,
        "animations": animations,
        "notes": notes,
        "doors_count": len(doors),
    }


def _load_raw_are(are_name):
    are_path = resolve_override_file(are_name, exts=["are"])
    if not are_path:
        raise FileNotFoundError(f"Area file not found: {are_name}")
    with open(are_path, "rb") as f:
        buf = bytearray(f.read())
    return are_path, buf, _unpack_sections(buf)


def set_area_script(are_name, bcs_resref):
    are_path = resolve_override_file(are_name, exts=["are"])
    if not are_path:
        raise FileNotFoundError(f"Area file not found: {are_name}")
    with open(are_path, "rb") as f:
        buf = bytearray(f.read())
    _write_str(buf, 0x94, 8, bcs_resref.upper())
    with open(are_path, "wb") as f:
        f.write(buf)
    rebuild_key()
    return read_area(are_path)


def _find_actor_index(actors, actor_ref):
    try:
        idx = int(actor_ref)
        if 0 <= idx < len(actors):
            return idx
    except ValueError:
        pass
    for act in actors:
        if act["name"].lower() == str(actor_ref).lower():
            return act["index"]
    raise KeyError(f"Actor '{actor_ref}' not found in area.")


def set_actor(are_name, actor_ref, pos=None, dlg=None, script=None, cre=None, new_name=None, orientation=None, script_general=None, script_class=None):
    info = read_area(are_name)
    idx = _find_actor_index(info["actors"], actor_ref)
    with open(info["path"], "rb") as f:
        buf = bytearray(f.read())
    act_off = struct.unpack("<I", buf[0x54:0x58])[0]
    base = act_off + idx * 272

    if new_name is not None:
        _write_str(buf, base, 32, new_name)
    if pos is not None:
        x_s, y_s = str(pos).split(",", 1)
        x, y = int(x_s.strip()), int(y_s.strip())
        struct.pack_into("<HHHH", buf, base + 0x20, x, y, x, y)
    if orientation is not None:
        struct.pack_into("<I", buf, base + 0x34, int(orientation) & 15)
    if dlg is not None:
        _write_str(buf, base + 0x48, 8, dlg.upper())
    if script is not None:
        _write_str(buf, base + 0x50, 8, script.upper())
    if script_general is not None:
        _write_str(buf, base + 0x58, 8, script_general.upper())
    if script_class is not None:
        _write_str(buf, base + 0x60, 8, script_class.upper())
    if cre is not None:
        _write_str(buf, base + 0x80, 8, cre.upper())

    with open(info["path"], "wb") as f:
        f.write(buf)
    rebuild_key()
    return read_area(info["path"])


def add_actor(are_name, name, cre_resref, x, y, dlg="", script="", orientation=0):
    are_path, buf, sec = _load_raw_are(are_name)
    rec = bytearray(272)
    _write_str(rec, 0x00, 32, name)
    struct.pack_into("<HHHH", rec, 0x20, int(x), int(y), int(x), int(y))
    struct.pack_into("<I", rec, 0x28, 1)  # AF_CRE_NOT_LOADED
    struct.pack_into("<I", rec, 0x34, int(orientation) & 15)
    struct.pack_into("<I", rec, 0x40, 0xFFFFFFFF)
    _write_str(rec, 0x48, 8, (dlg or "").upper())
    _write_str(rec, 0x50, 8, (script or "").upper())
    _write_str(rec, 0x80, 8, cre_resref.upper())

    act_idx = len(sec["actors"]) // 272
    sec["actors"].extend(rec)
    sec["_actor_cres"].append((act_idx, bytearray()))
    out = _repack_are(buf, sec)
    with open(are_path, "wb") as f:
        f.write(out)
    rebuild_key()
    return read_area(are_path)


def _append_rect_vertices(sec, x0, y0, x1, y1):
    """Append 4 rectangle corners to vertices section and return (first_vertex, 4)."""
    first_v = len(sec["vertices"]) // 4
    pts = [(x0, y0), (x1, y0), (x1, y1), (x0, y1)]
    for vx, vy in pts:
        sec["vertices"].extend(struct.pack("<HH", max(0, int(vx)), max(0, int(vy))))
    return first_v, 4


def add_area_object(are_name, kind, obj):
    """Add any of the 8 ARE V1.0 object types (region, container, door, entrance, spawn, ambient, animation, note, actor)."""
    kind_l = kind.lower()
    if kind_l == "actor":
        return add_actor(
            are_name,
            obj.get("name", "Actor"),
            obj.get("cre", "protagon"),
            obj.get("x", 300),
            obj.get("y", 300),
            dlg=obj.get("dialog", ""),
            script=obj.get("script_override", ""),
            orientation=obj.get("orientation", 0),
        )

    are_path, buf, sec = _load_raw_are(are_name)
    x = int(obj.get("x", 300))
    y = int(obj.get("y", 300))

    if kind_l in ("region", "trigger"):
        w = int(obj.get("w", 48))
        h = int(obj.get("h", 48))
        x0, y0, x1, y1 = max(0, x - w // 2), max(0, y - h // 2), x + w // 2, y + h // 2
        vfirst, vcnt = _append_rect_vertices(sec, x0, y0, x1, y1)
        rec = bytearray(196)
        _write_str(rec, 0x00, 32, obj.get("name", "Region"))
        rtype = int(obj.get("type_id", 1))
        cursor = int(obj.get("cursor", 34 if rtype == 2 else 22))
        struct.pack_into("<HHHHHHIII", rec, 0x20, rtype, x0, y0, x1, y1, vcnt, vfirst, 0, cursor)
        _write_str(rec, 0x38, 8, (obj.get("dest") or "").upper())
        _write_str(rec, 0x40, 32, obj.get("entrance") or "")
        info_txt = obj.get("info_text", "")
        iref = add_string(info_txt, reuse_existing=True) if info_txt else 0xFFFFFFFF
        struct.pack_into(
            "<IIHHHH",
            rec,
            0x60,
            int(obj.get("flags", 0)),
            iref,
            int(obj.get("trap_detect", 0)),
            int(obj.get("trap_disarm", 0)),
            1 if obj.get("trapped") else 0,
            0,
        )
        _write_str(rec, 0x74, 8, (obj.get("key") or "").upper())
        _write_str(rec, 0x7C, 8, (obj.get("script") or "").upper())
        sec["regions"].extend(rec)

    elif kind_l == "entrance":
        rec = bytearray(104)
        _write_str(rec, 0x00, 32, obj.get("name", "ENTRANCE"))
        struct.pack_into("<HHH", rec, 0x20, x, y, int(obj.get("face", 0)) & 15)
        sec["entrances"].extend(rec)

    elif kind_l == "container":
        w, h = 44, 36
        x0, y0, x1, y1 = max(0, x - w // 2), max(0, y - h // 2), x + w // 2, y + h // 2
        vfirst, vcnt = _append_rect_vertices(sec, x0, y0, x1, y1)
        itm_first = len(sec["items"]) // 20
        items_in = obj.get("items", [])
        for it in items_in:
            ir = bytearray(20)
            _write_str(ir, 0x00, 8, it.get("resref", "").upper())
            struct.pack_into("<HHHHI", ir, 0x08, 0, int(it.get("charges", 1)), 0, 0, int(it.get("flags", 1)))
            sec["items"].extend(ir)
        rec = bytearray(192)
        _write_str(rec, 0x00, 32, obj.get("name", "Container"))
        cflags = int(obj.get("flags", 1 if obj.get("locked") else 0))
        struct.pack_into(
            "<HHHH IHHHHHH HHHHII",
            rec,
            0x20,
            x,
            y,
            int(obj.get("type_id", 2)),
            int(obj.get("lock_diff", 0)),
            cflags,
            int(obj.get("trap_detect", 0)),
            int(obj.get("trap_disarm", 0)),
            1 if obj.get("trapped") else 0,
            0,
            x,
            y,
            x0,
            y0,
            x1,
            y1,
            itm_first,
            len(items_in),
        )
        _write_str(rec, 0x48, 8, (obj.get("script") or "").upper())
        struct.pack_into("<IH", rec, 0x50, vfirst, vcnt)
        _write_str(rec, 0x78, 8, (obj.get("key") or "").upper())
        struct.pack_into("<I", rec, 0x84, 0xFFFFFFFF)
        sec["containers"].extend(rec)

    elif kind_l == "door":
        w, h = 48, 48
        x0, y0, x1, y1 = max(0, x - w // 2), max(0, y - h // 2), x + w // 2, y + h // 2
        ovf, ovc = _append_rect_vertices(sec, x0, y0, x1, y1)
        cvf, cvc = _append_rect_vertices(sec, x0, y0, x1, y1)
        rec = bytearray(200)
        dname = obj.get("name", "DOOR_01")
        did = (obj.get("door_id") or dname)[:8].upper()
        _write_str(rec, 0x00, 32, dname)
        _write_str(rec, 0x20, 8, did)
        dflags = int(obj.get("flags", 2 if obj.get("locked") else 0))
        struct.pack_into("<I", rec, 0x28, dflags)
        struct.pack_into("<IHH I", rec, 0x2C, ovf, ovc, cvc, cvf)
        struct.pack_into("<HHHHHHHH", rec, 0x38, x0, y0, x1, y1, x0, y0, x1, y1)
        _write_str(rec, 0x58, 8, (obj.get("open_sound") or "").upper())
        _write_str(rec, 0x60, 8, (obj.get("close_sound") or "").upper())
        _write_str(rec, 0x78, 8, (obj.get("key") or "").upper())
        _write_str(rec, 0x80, 8, (obj.get("script") or "").upper())
        struct.pack_into("<II", rec, 0x88, 0, int(obj.get("lock_diff", 0)))
        struct.pack_into("<I", rec, 0x98, 0xFFFFFFFF)
        struct.pack_into("<I", rec, 0xB8, 0xFFFFFFFF)
        sec["doors"].extend(rec)

    elif kind_l == "spawn":
        rec = bytearray(200)
        _write_str(rec, 0x00, 32, obj.get("name", "SpawnPt"))
        struct.pack_into("<HH", rec, 0x20, x, y)
        cres = obj.get("creatures", [])[:10]
        for j, c in enumerate(cres):
            _write_str(rec, 0x24 + j * 8, 8, c.upper())
        struct.pack_into("<HHHH", rec, 0x74, len(cres), int(obj.get("difficulty", 1)), int(obj.get("frequency", 30)), 0)
        struct.pack_into("<HH", rec, 0x84, int(obj.get("max_creatures", 1)), 1 if obj.get("enabled", True) else 0)
        struct.pack_into("<IHH", rec, 0x88, 0xFFFFFFFF, 100, 100)
        sec["spawns"].extend(rec)

    elif kind_l == "ambient":
        rec = bytearray(212)
        _write_str(rec, 0x00, 32, obj.get("name", "Ambient"))
        struct.pack_into("<HHH", rec, 0x20, x, y, int(obj.get("radius", 320)))
        struct.pack_into("<H", rec, 0x2E, int(obj.get("volume", 80)))
        wav = (obj.get("wav") or "").upper()
        if wav:
            _write_str(rec, 0x30, 8, wav)
            struct.pack_into("<H", rec, 0x80, 1)
        struct.pack_into("<II", rec, 0x84, 5, 1)
        struct.pack_into("<II", rec, 0x8C, 0xFFFFFFFF, int(obj.get("flags", 3)))
        sec["ambients"].extend(rec)

    elif kind_l == "animation":
        rec = bytearray(76)
        _write_str(rec, 0x00, 32, obj.get("name", "Anim"))
        struct.pack_into("<HH", rec, 0x20, x, y)
        struct.pack_into("<I", rec, 0x24, 0xFFFFFFFF)
        _write_str(rec, 0x28, 8, (obj.get("bam") or "SWIRL").upper())
        struct.pack_into("<HH", rec, 0x30, int(obj.get("seq", 0)), int(obj.get("frame", 0)))
        struct.pack_into("<I", rec, 0x34, 0x0003)  # Active + Blend
        sec["animations"].extend(rec)

    elif kind_l == "note":
        rec = bytearray(52)
        sref = add_string(obj.get("text", "Map Note"), reuse_existing=True)
        struct.pack_into("<HHIHH", rec, 0x00, x, y, sref, 1, int(obj.get("color", 0)))
        sec["notes"].extend(rec)

    else:
        raise ValueError(f"Unsupported ARE object kind: {kind}")

    out = _repack_are(buf, sec)
    with open(are_path, "wb") as f:
        f.write(out)
    rebuild_key()
    return read_area(are_path)


def save_area_object(are_name, kind, idx, obj):
    """Update an existing ARE V1.0 object by kind and index."""
    kind_l = kind.lower()
    if kind_l == "actor":
        pos_s = f"{int(obj['x'])},{int(obj['y'])}" if ("x" in obj and "y" in obj) else None
        return set_actor(
            are_name,
            idx,
            pos=pos_s,
            dlg=obj.get("dialog"),
            script=obj.get("script_override"),
            cre=obj.get("cre"),
            new_name=obj.get("name"),
            orientation=obj.get("orientation"),
        )

    are_path, buf, sec = _load_raw_are(are_name)
    idx = int(idx)
    x = int(obj.get("x", 0))
    y = int(obj.get("y", 0))

    if kind_l in ("region", "trigger"):
        rb = sec["regions"]
        b = idx * 196
        w = int(obj.get("w", 48))
        h = int(obj.get("h", 48))
        x0, y0, x1, y1 = max(0, x - w // 2), max(0, y - h // 2), x + w // 2, y + h // 2
        if "name" in obj:
            _write_str(rb, b, 32, obj["name"])
        if "type_id" in obj:
            struct.pack_into("<H", rb, b + 0x20, int(obj["type_id"]))
        # Update bounding box & vertices
        vcnt, vfirst = struct.unpack("<HI", rb[b + 0x2A : b + 0x30])
        if vcnt == 0:
            vfirst, vcnt = _append_rect_vertices(sec, x0, y0, x1, y1)
            struct.pack_into("<HI", rb, b + 0x2A, vcnt, vfirst)
        elif vfirst + vcnt <= len(sec["vertices"]) // 4:
            # Translate existing vertices to match new center
            old_x0, old_y0, old_x1, old_y1 = struct.unpack("<HHHH", rb[b + 0x22 : b + 0x2A])
            dx = x - (old_x0 + old_x1) // 2
            dy = y - (old_y0 + old_y1) // 2
            x0, y0, x1, y1 = max(0, old_x0 + dx), max(0, old_y0 + dy), max(0, old_x1 + dx), max(0, old_y1 + dy)
            for vi in range(vcnt):
                vp = (vfirst + vi) * 4
                vx, vy = struct.unpack("<HH", sec["vertices"][vp : vp + 4])
                struct.pack_into("<HH", sec["vertices"], vp, max(0, vx + dx), max(0, vy + dy))
        struct.pack_into("<HHHH", rb, b + 0x22, x0, y0, x1, y1)
        if "dest" in obj:
            _write_str(rb, b + 0x38, 8, obj["dest"].upper())
        if "entrance" in obj:
            _write_str(rb, b + 0x40, 32, obj["entrance"])
        if "info_text" in obj and obj["info_text"]:
            iref = add_string(obj["info_text"], reuse_existing=True)
            struct.pack_into("<I", rb, b + 0x64, iref)
        if "trap_detect" in obj:
            struct.pack_into("<H", rb, b + 0x68, int(obj["trap_detect"]))
        if "trap_disarm" in obj:
            struct.pack_into("<H", rb, b + 0x6A, int(obj["trap_disarm"]))
        if "trapped" in obj:
            struct.pack_into("<H", rb, b + 0x6C, 1 if obj["trapped"] else 0)
        if "key" in obj:
            _write_str(rb, b + 0x74, 8, obj["key"].upper())
        if "script" in obj:
            _write_str(rb, b + 0x7C, 8, obj["script"].upper())

    elif kind_l == "entrance":
        eb = sec["entrances"]
        b = idx * 104
        if "name" in obj:
            _write_str(eb, b, 32, obj["name"])
        struct.pack_into("<HHH", eb, b + 0x20, x, y, int(obj.get("face", 0)) & 15)

    elif kind_l == "container":
        cb = sec["containers"]
        b = idx * 192
        if "name" in obj:
            _write_str(cb, b, 32, obj["name"])
        old_x, old_y = struct.unpack("<HH", cb[b + 0x20 : b + 0x24])
        dx, dy = x - old_x, y - old_y
        struct.pack_into("<HH", cb, b + 0x20, x, y)
        struct.pack_into("<HHHH", cb, b + 0x24, int(obj.get("type_id", 2)), int(obj.get("lock_diff", 0)), int(obj.get("flags", 1 if obj.get("locked") else 0)) & 0xFFFF, 0)
        struct.pack_into("<I", cb, b + 0x28, 1 if obj.get("locked") else 0)
        struct.pack_into("<HHHH", cb, b + 0x2C, int(obj.get("trap_detect", 0)), int(obj.get("trap_disarm", 0)), 1 if obj.get("trapped") else 0, 0)
        struct.pack_into("<HHHH", cb, b + 0x38, max(0, x - 22), max(0, y - 18), x + 22, y + 18)
        vfirst, vcnt = struct.unpack("<IH", cb[b + 0x50 : b + 0x56])
        for vi in range(vcnt):
            vp = (vfirst + vi) * 4
            if vp + 4 <= len(sec["vertices"]):
                vx, vy = struct.unpack("<HH", sec["vertices"][vp : vp + 4])
                struct.pack_into("<HH", sec["vertices"], vp, max(0, vx + dx), max(0, vy + dy))
        _write_str(cb, b + 0x48, 8, (obj.get("script") or "").upper())
        _write_str(cb, b + 0x78, 8, (obj.get("key") or "").upper())
        if "items" in obj:
            # Rebuild item array cleanly for all containers
            old_ib = bytes(sec["items"])
            new_ib = bytearray()
            for ci in range(len(cb) // 192):
                cb_i = ci * 192
                c_i_first, c_i_cnt = struct.unpack("<II", cb[cb_i + 0x40 : cb_i + 0x48])
                new_first = len(new_ib) // 20
                if ci == idx:
                    for it in obj["items"]:
                        ir = bytearray(20)
                        _write_str(ir, 0, 8, it.get("resref", "").upper())
                        struct.pack_into("<HHHHI", ir, 8, 0, int(it.get("charges", 1)), 0, 0, int(it.get("flags", 1)))
                        new_ib.extend(ir)
                    new_cnt = len(obj["items"])
                else:
                    for j in range(c_i_cnt):
                        new_ib.extend(old_ib[(c_i_first + j) * 20 : (c_i_first + j + 1) * 20])
                    new_cnt = c_i_cnt
                struct.pack_into("<II", cb, cb_i + 0x40, new_first, new_cnt)
            sec["items"] = new_ib

    elif kind_l == "door":
        db = sec["doors"]
        b = idx * 200
        if "name" in obj:
            _write_str(db, b, 32, obj["name"])
        if "door_id" in obj:
            _write_str(db, b + 0x20, 8, obj["door_id"].upper())
        struct.pack_into("<I", db, b + 0x28, int(obj.get("flags", 2 if obj.get("locked") else 0)))
        struct.pack_into("<HHHHHHHH", db, b + 0x38, max(0, x - 24), max(0, y - 24), x + 24, y + 24, max(0, x - 24), max(0, y - 24), x + 24, y + 24)
        _write_str(db, b + 0x58, 8, (obj.get("open_sound") or "").upper())
        _write_str(db, b + 0x60, 8, (obj.get("close_sound") or "").upper())
        _write_str(db, b + 0x78, 8, (obj.get("key") or "").upper())
        _write_str(db, b + 0x80, 8, (obj.get("script") or "").upper())
        struct.pack_into("<II", db, b + 0x88, 0, int(obj.get("lock_diff", 0)))

    elif kind_l == "spawn":
        sb = sec["spawns"]
        b = idx * 200
        if "name" in obj:
            _write_str(sb, b, 32, obj["name"])
        struct.pack_into("<HH", sb, b + 0x20, x, y)
        if "creatures" in obj:
            cres = obj["creatures"][:10]
            for j in range(10):
                _write_str(sb, b + 0x24 + j * 8, 8, cres[j].upper() if j < len(cres) else "")
            struct.pack_into("<H", sb, b + 0x74, len(cres))
        struct.pack_into("<HH", sb, b + 0x78, int(obj.get("frequency", 30)), 0)
        struct.pack_into("<HH", sb, b + 0x84, int(obj.get("max_creatures", 1)), 1 if obj.get("enabled", True) else 0)

    elif kind_l == "ambient":
        ab = sec["ambients"]
        b = idx * 212
        if "name" in obj:
            _write_str(ab, b, 32, obj["name"])
        struct.pack_into("<HHH", ab, b + 0x20, x, y, int(obj.get("radius", 320)))
        struct.pack_into("<H", ab, b + 0x2E, int(obj.get("volume", 80)))
        if "wav" in obj:
            _write_str(ab, b + 0x30, 8, obj["wav"].upper())
            struct.pack_into("<H", ab, b + 0x80, 1 if obj["wav"] else 0)

    elif kind_l == "animation":
        anb = sec["animations"]
        b = idx * 76
        if "name" in obj:
            _write_str(anb, b, 32, obj["name"])
        struct.pack_into("<HH", anb, b + 0x20, x, y)
        if "bam" in obj:
            _write_str(anb, b + 0x28, 8, obj["bam"].upper())

    elif kind_l == "note":
        nb = sec["notes"]
        b = idx * 52
        sref = add_string(obj.get("text", "Map Note"), reuse_existing=True)
        struct.pack_into("<HHIHH", nb, b, x, y, sref, 1, int(obj.get("color", 0)))

    out = _repack_are(buf, sec)
    with open(are_path, "wb") as f:
        f.write(out)
    rebuild_key()
    return read_area(are_path)


def delete_area_object(are_name, kind, idx):
    """Delete an object record from an ARE V1.0 section cleanly."""
    kind_l = kind.lower()
    sec_map = {
        "actor": ("actors", 272),
        "region": ("regions", 196),
        "trigger": ("regions", 196),
        "spawn": ("spawns", 200),
        "entrance": ("entrances", 104),
        "container": ("containers", 192),
        "door": ("doors", 200),
        "ambient": ("ambients", 212),
        "animation": ("animations", 76),
        "note": ("notes", 52),
    }
    if kind_l not in sec_map:
        raise ValueError(f"Unsupported ARE object kind: {kind}")
    skey, rec_sz = sec_map[kind_l]
    are_path, buf, sec = _load_raw_are(are_name)
    idx = int(idx)
    blob = sec[skey]
    cnt = len(blob) // rec_sz
    if idx < 0 or idx >= cnt:
        raise IndexError(f"Index {idx} out of range for {kind}")
    del blob[idx * rec_sz : (idx + 1) * rec_sz]
    if kind_l == "actor":
        sec["_actor_cres"] = [(i - (1 if i > idx else 0), cb) for i, cb in sec["_actor_cres"] if i != idx]
    out = _repack_are(buf, sec)
    with open(are_path, "wb") as f:
        f.write(out)
    rebuild_key()
    return read_area(are_path)


def paint_area_mask(wed, mask_type, world_w, world_h, points, value=1, brush=2):
    """Paint walkmesh (SR.BMP), lightmap (LM.BMP), or heightmap (HT.BMP)."""
    suffix = {"sr": "SR", "lm": "LM", "ht": "HT"}.get(mask_type.lower(), "SR")
    bmp_p = resolve_override_file(f"{wed}{suffix}", exts=["bmp"])
    if not bmp_p:
        return {"ok": False}
    with Image.open(bmp_p) as src:
        im = src.copy()
    sw, sh = im.size
    rad = max(0, int(brush) - 1)
    px = im.load()
    for pt in points:
        sx = int(pt[0] * sw / max(1, int(world_w)))
        sy = int(pt[1] * sh / max(1, int(world_h)))
        for dy in range(-rad, rad + 1):
            for dx in range(-rad, rad + 1):
                nx, ny = sx + dx, sy + dy
                if 0 <= nx < sw and 0 <= ny < sh:
                    px[nx, ny] = int(value)
    im.save(bmp_p)
    return {"ok": True, "path": bmp_p}


def render_ascii_map(are_name, width=76, height=28):
    """Render an ASCII walkmesh + object placement map for an area."""
    info = read_area(are_name)
    sr_path = resolve_override_file(f"{info['wed']}SR", exts=["bmp"])
    grid = [["." for _ in range(width)] for _ in range(height)]

    if sr_path and os.path.exists(sr_path):
        with Image.open(sr_path) as sr:
            sw, sh = sr.size
            px = sr.load()
            for row in range(height):
                sy = min(sh - 1, int(row * sh / height))
                for col in range(width):
                    sx = min(sw - 1, int(col * sw / width))
                    val = px[sx, sy]
                    grid[row][col] = "." if val in (1, 2, 3, 4, 5, 6, 7, 9, 14, 15) else "#"

    world_w, world_h = 1600, 1152
    wed_path = resolve_override_file(info["wed"], exts=["wed"])
    if wed_path:
        with open(wed_path, "rb") as f:
            ovl_off = struct.unpack("<I", f.read(20)[16:20])[0]
            f.seek(ovl_off)
            tw, th = struct.unpack("<HH", f.read(4))
            world_w, world_h = tw * 64, th * 64

    def _plot(wx, wy, ch):
        col = max(0, min(width - 1, int(wx * width / world_w)))
        row = max(0, min(height - 1, int(wy * height / world_h)))
        grid[row][col] = ch

    legend = []
    for ent in info["entrances"]:
        _plot(ent["x"], ent["y"], "E")
    for door in info["doors"]:
        _plot(door["x"], door["y"], "D")
    for cont in info["containers"]:
        _plot(cont["x"], cont["y"], "C")
    for reg in info["regions"]:
        _plot(reg["cx"], reg["cy"], "T")
    for act in info["actors"]:
        _plot(act["x"], act["y"], "A")
        legend.append(f"A={act['name']}({act['cre']}@{act['x']},{act['y']})")

    lines = [
        f"=== WALKABLE AREA MAP: {info['file']} ({world_w}x{world_h}) ===",
        "Legend: '.' Walkable | '#' Blocked | 'A' Actor | 'T' Trigger | 'D' Door | 'C' Container | 'E' Entrance",
        "+" + "-" * width + "+",
    ]
    for row in grid:
        lines.append("|" + "".join(row) + "|")
    lines.append("+" + "-" * width + "+")
    if legend:
        lines.append("Markers: " + " | ".join(legend))
    return "\n".join(lines)
