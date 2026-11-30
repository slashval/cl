"""Full Blueprint Editors for Creatures (.cre), Items (.itm), Spells (.spl), Stores (.sto), Worldmap (.wmp), and Rules (.2da/.ids)."""

import os
import struct

from . import OVERRIDE_DIR, open_in_editor, resolve_override_file
from .key_mgr import rebuild_key
from .tlk_mgr import add_string, get_string


def _read_resref(buf, off):
    return buf[off : off + 8].split(b"\x00", 1)[0].decode("ascii", errors="replace")


def _write_resref(buf, off, val):
    raw = (val or "").encode("ascii", errors="ignore")[:8]
    buf[off : off + 8] = raw + b"\x00" * (8 - len(raw))


def _read_var(buf, off):
    return buf[off : off + 32].split(b"\x00", 1)[0].decode("ascii", errors="replace")


def _write_var(buf, off, val):
    raw = (val or "").encode("ascii", errors="ignore")[:32]
    buf[off : off + 32] = raw + b"\x00" * (32 - len(raw))


# --- CREATURE BLUEPRINTS (.cre V1.0) ---

def list_creatures():
    files = sorted(f for f in os.listdir(OVERRIDE_DIR) if f.lower().endswith(".cre"))
    return [read_creature(os.path.join(OVERRIDE_DIR, fn)) for fn in files]


def read_creature(cre_path):
    with open(cre_path, "rb") as f:
        d = f.read()
    if d[:8] != b"CRE V1.0":
        raise ValueError(f"Unsupported CRE version in {cre_path}: {d[:8]!r}")
    long_ref, short_ref = struct.unpack("<II", d[8:16])
    xp_val, xp, gold = struct.unpack("<III", d[0x14:0x20])
    cur_hp, max_hp, anim_id = struct.unpack("<HHI", d[0x24:0x2C])
    ac_nat, ac_eff = struct.unpack("<hh", d[0x46:0x4A])
    thac0, apr = struct.unpack("<bB", d[0x52:0x54])
    lvl1, lvl2, lvl3 = struct.unpack("<BBB", d[0x234:0x237])
    c_str, c_strx, c_int, c_wis, c_dex, c_con, c_cha = struct.unpack("<BBBBBBB", d[0x238:0x23F])
    ea, gen, race, cls_id, spec, gend = struct.unpack("<BBBBBB", d[0x270:0x276])
    align = d[0x27B]

    known_off, known_cnt = struct.unpack("<II", d[0x2A0:0x2A8])
    itm_off, itm_cnt = struct.unpack("<II", d[0x2BC:0x2C4])
    items = []
    if itm_off and itm_cnt and itm_off + itm_cnt * 20 <= len(d):
        for i in range(itm_cnt):
            p = itm_off + i * 20
            items.append({"resref": _read_resref(d, p), "charges": struct.unpack("<H", d[p + 10 : p + 12])[0]})
    spells = []
    if known_off and known_cnt and known_off + known_cnt * 12 <= len(d):
        for i in range(known_cnt):
            p = known_off + i * 12
            sp_res = _read_resref(d, p)
            sp_lvl, sp_type = struct.unpack("<HH", d[p + 8 : p + 12])
            spells.append({"resref": sp_res, "level": sp_lvl + 1, "type": sp_type})

    return {
        "file": os.path.basename(cre_path),
        "path": cre_path,
        "long_ref": long_ref,
        "long_name": get_string(long_ref) or "",
        "short_ref": short_ref,
        "short_name": get_string(short_ref) or "",
        "xp_val": xp_val,
        "xp": xp,
        "gold": gold,
        "hp": cur_hp,
        "max_hp": max_hp,
        "ac": ac_eff,
        "ac_natural": ac_nat,
        "thac0": thac0,
        "apr": apr,
        "level": lvl1,
        "str": c_str,
        "dex": c_dex,
        "con": c_con,
        "int": c_int,
        "wis": c_wis,
        "cha": c_cha,
        "ea": ea,
        "race": race,
        "class_id": cls_id,
        "gender": gend,
        "alignment": align,
        "anim_id": f"0x{anim_id:04X}",
        "portrait_small": _read_resref(d, 0x34),
        "portrait_large": _read_resref(d, 0x3C),
        "script_override": _read_resref(d, 0x248),
        "script_class": _read_resref(d, 0x250),
        "script_race": _read_resref(d, 0x258),
        "script_general": _read_resref(d, 0x260),
        "script_default": _read_resref(d, 0x268),
        "script_name": _read_var(d, 0x280),
        "dialog": _read_resref(d, 0x2CC),
        "items": items,
        "spells": spells,
    }


def update_creature(
    name,
    long_name=None,
    short_name=None,
    hp=None,
    dlg=None,
    script=None,
    script_class=None,
    script_general=None,
    script_default=None,
    portrait=None,
    script_name=None,
    ac=None,
    thac0=None,
    gold=None,
    xp_val=None,
    level=None,
    stats=None,
    anim_id=None,
    ea=None,
    race=None,
    class_id=None,
    gender=None,
    alignment=None,
    spells=None,
):
    cre_path = resolve_override_file(name, exts=["cre"])
    if not cre_path:
        raise FileNotFoundError(f"Creature blueprint not found: {name}")
    with open(cre_path, "rb") as f:
        buf = bytearray(f.read())

    if long_name is not None:
        ref = add_string(long_name, reuse_existing=True)
        struct.pack_into("<I", buf, 8, ref)
        if short_name is None:
            struct.pack_into("<I", buf, 12, ref)
    if short_name is not None:
        ref = add_string(short_name, reuse_existing=True)
        struct.pack_into("<I", buf, 12, ref)
    if xp_val is not None:
        struct.pack_into("<I", buf, 0x14, int(xp_val))
    if gold is not None:
        struct.pack_into("<I", buf, 0x1C, int(gold))
    if hp is not None:
        struct.pack_into("<HH", buf, 0x24, int(hp), int(hp))
    if anim_id is not None:
        val = int(str(anim_id), 0)
        struct.pack_into("<I", buf, 0x28, val)
    if portrait is not None:
        _write_resref(buf, 0x34, portrait)
        _write_resref(buf, 0x3C, portrait)
    if ac is not None:
        struct.pack_into("<hh", buf, 0x46, int(ac), int(ac))
    if thac0 is not None:
        struct.pack_into("<b", buf, 0x52, int(thac0))
    if level is not None:
        buf[0x234] = max(1, min(99, int(level)))
    if stats:
        stat_map = {"str": 0x238, "int": 0x23A, "wis": 0x23B, "dex": 0x23C, "con": 0x23D, "cha": 0x23E}
        for k, off in stat_map.items():
            if k in stats:
                buf[off] = max(1, min(25, int(stats[k])))
    if ea is not None:
        buf[0x270] = int(ea) & 0xFF
    if race is not None:
        buf[0x272] = int(race) & 0xFF
    if class_id is not None:
        buf[0x273] = int(class_id) & 0xFF
    if gender is not None:
        buf[0x275] = int(gender) & 0xFF
    if alignment is not None:
        buf[0x27B] = int(alignment) & 0xFF
    if script is not None:
        _write_resref(buf, 0x248, script.upper())
    if script_class is not None:
        _write_resref(buf, 0x250, script_class.upper())
    if script_general is not None:
        _write_resref(buf, 0x260, script_general.upper())
    if script_default is not None:
        _write_resref(buf, 0x268, script_default.upper())
    if script_name is not None:
        _write_var(buf, 0x280, script_name)
    if dlg is not None:
        _write_resref(buf, 0x2CC, dlg.upper())
    if spells is not None:
        clean_spells = [s for s in spells if (s.get("resref") or "").strip()]
        if clean_spells:
            new_off = len(buf)
            for s in clean_spells:
                rec = bytearray(12)
                _write_resref(rec, 0, s["resref"].strip().upper())
                sp_lvl = max(0, int(s.get("level", 1)) - 1)
                sp_type = int(s.get("type", 1))
                struct.pack_into("<HH", rec, 8, sp_lvl, sp_type)
                buf.extend(rec)
            struct.pack_into("<II", buf, 0x2A0, new_off, len(clean_spells))
        else:
            struct.pack_into("<II", buf, 0x2A0, 0, 0)

    with open(cre_path, "wb") as f:
        f.write(buf)
    rebuild_key()
    return read_creature(cre_path)


def new_creature(name, base="protagon", long_name=None, short_name=None, hp=None, dlg=None, script=None, portrait=None, **extra):
    stem = os.path.splitext(os.path.basename(name))[0].lower()
    if len(stem.encode("ascii")) > 8:
        raise ValueError(f"Creature ResRef '{stem}' exceeds 8 ASCII chars.")
    base_path = resolve_override_file(base, exts=["cre"])
    if not base_path:
        raise FileNotFoundError(f"Base creature not found: {base}")
    dest = os.path.join(OVERRIDE_DIR, f"{stem}.cre")
    with open(base_path, "rb") as f:
        data = f.read()
    with open(dest, "wb") as f:
        f.write(data)
    return update_creature(
        dest,
        long_name=long_name or stem.title(),
        short_name=short_name,
        hp=hp,
        dlg=dlg,
        script=script,
        portrait=portrait,
        script_name=stem,
        **extra,
    )


def duplicate_creature(src_name, dst_name):
    return new_creature(dst_name, base=src_name, long_name=dst_name.title())


def delete_creature(name):
    p = resolve_override_file(name, exts=["cre"])
    if not p or not os.path.exists(p):
        raise FileNotFoundError(f"Creature not found: {name}")
    os.remove(p)
    rebuild_key()
    return {"ok": True}


# --- ITEM BLUEPRINTS (.itm V1) ---

def list_items():
    files = sorted(f for f in os.listdir(OVERRIDE_DIR) if f.lower().endswith(".itm"))
    return [read_item(os.path.join(OVERRIDE_DIR, fn)) for fn in files]


def _unpack_effects(d, fx_off, fx_idx, fx_cnt):
    out = []
    if not fx_off or not fx_cnt:
        return out
    for i in range(fx_cnt):
        fp = fx_off + (fx_idx + i) * 48
        if fp + 48 > len(d):
            break
        opcode, tgt, pwr = struct.unpack("<HBB", d[fp : fp + 4])
        p1, p2 = struct.unpack("<II", d[fp + 4 : fp + 12])
        timing = d[fp + 12]
        dur = struct.unpack("<I", d[fp + 14 : fp + 18])[0]
        prob1 = d[fp + 18]
        resref = _read_resref(d, fp + 0x14)
        out.append({
            "opcode": opcode,
            "target": tgt,
            "power": pwr,
            "param1": p1,
            "param2": p2,
            "timing": timing,
            "duration": dur,
            "prob1": prob1,
            "resref": resref,
        })
    return out


def _pack_effect(fx):
    rec = bytearray(48)
    opcode = int(fx.get("opcode", 0))
    tgt = int(fx.get("target", 2)) & 0xFF
    pwr = int(fx.get("power", 0)) & 0xFF
    p1 = int(fx.get("param1", 0)) & 0xFFFFFFFF
    p2 = int(fx.get("param2", 0)) & 0xFFFFFFFF
    timing = int(fx.get("timing", 1)) & 0xFF
    dur = int(fx.get("duration", 0)) & 0xFFFFFFFF
    prob1 = int(fx.get("prob1", 100)) & 0xFF
    struct.pack_into("<HBBII B B I B B", rec, 0x00, opcode, tgt, pwr, p1, p2, timing, 0, dur, prob1, 0)
    _write_resref(rec, 0x14, (fx.get("resref") or "").upper())
    return bytes(rec)


def read_item(itm_path):
    with open(itm_path, "rb") as f:
        d = f.read()
    if d[:8] != b"ITM V1  ":
        raise ValueError(f"Unsupported ITM version in {itm_path}: {d[:8]!r}")
    unid_ref, id_ref = struct.unpack("<II", d[8:16])
    itype = struct.unpack("<H", d[0x1C:0x1E])[0]
    usability = struct.unpack("<I", d[0x1E:0x22])[0]
    min_str = struct.unpack("<H", d[0x26:0x28])[0]
    price, max_stack = struct.unpack("<IH", d[0x34:0x3A])
    icon = _read_resref(d, 0x3A)
    lore = struct.unpack("<H", d[0x42:0x44])[0]
    ground_icon = _read_resref(d, 0x44)
    weight = struct.unpack("<I", d[0x4C:0x50])[0]
    unid_desc, id_desc = struct.unpack("<II", d[0x50:0x58])
    enchant = struct.unpack("<I", d[0x60:0x64])[0]
    fx_off, fx_idx, fx_cnt = struct.unpack("<IHH", d[0x6A:0x72])
    effects = _unpack_effects(d, fx_off, fx_idx, fx_cnt)
    return {
        "file": os.path.basename(itm_path),
        "path": itm_path,
        "name_ref": id_ref,
        "unid_name": get_string(unid_ref) or "",
        "name": get_string(id_ref) or get_string(unid_ref) or "",
        "type": itype,
        "usability": usability,
        "min_str": min_str,
        "price": price,
        "max_stack": max_stack,
        "lore": lore,
        "weight": weight,
        "enchantment": enchant,
        "icon": icon,
        "ground_icon": ground_icon,
        "desc_ref": id_desc,
        "desc": get_string(id_desc) or get_string(unid_desc) or "",
        "effects": effects,
    }


def update_item(name, item_name=None, unid_name=None, desc=None, price=None, weight=None, icon=None, itype=None, min_str=None, lore=None, enchantment=None, max_stack=None, effects=None):
    itm_path = resolve_override_file(name, exts=["itm"])
    if not itm_path:
        raise FileNotFoundError(f"Item blueprint not found: {name}")
    with open(itm_path, "rb") as f:
        buf = bytearray(f.read())
    if item_name is not None:
        id_ref = add_string(item_name, reuse_existing=True)
        struct.pack_into("<I", buf, 0x0C, id_ref)
        if unid_name is None:
            struct.pack_into("<I", buf, 0x08, id_ref)
    if unid_name is not None:
        struct.pack_into("<I", buf, 0x08, add_string(unid_name, reuse_existing=True))
    if itype is not None:
        struct.pack_into("<H", buf, 0x1C, int(itype))
    if min_str is not None:
        struct.pack_into("<H", buf, 0x26, int(min_str))
    if desc is not None:
        dref = add_string(desc, reuse_existing=True)
        struct.pack_into("<II", buf, 0x50, dref, dref)
    if price is not None:
        struct.pack_into("<I", buf, 0x34, int(price))
    if max_stack is not None:
        struct.pack_into("<H", buf, 0x38, max(1, int(max_stack)))
    if icon is not None:
        _write_resref(buf, 0x3A, icon.upper())
    if lore is not None:
        struct.pack_into("<H", buf, 0x42, int(lore))
    if weight is not None:
        struct.pack_into("<I", buf, 0x4C, int(weight))
    if enchantment is not None:
        struct.pack_into("<I", buf, 0x60, int(enchantment))
    if effects is not None:
        ab_off, ab_cnt = struct.unpack("<IH", buf[0x64:0x6A])
        max_ab_fx = 0
        for i in range(ab_cnt):
            ap = ab_off + i * 56
            if ap + 0x22 <= len(buf):
                af_cnt, af_idx = struct.unpack("<HH", buf[ap + 0x1E : ap + 0x22])
                max_ab_fx = max(max_ab_fx, af_idx + af_cnt)
        fx_off = struct.unpack("<I", buf[0x6A:0x6E])[0]
        if max_ab_fx == 0:
            fx_off = max(0x72, ab_off + ab_cnt * 56)
            buf = buf[:fx_off] + b"".join(_pack_effect(fx) for fx in effects)
            struct.pack_into("<IHH", buf, 0x6A, fx_off, 0, len(effects))
        else:
            keep_bytes = buf[fx_off : fx_off + max_ab_fx * 48] if fx_off + max_ab_fx * 48 <= len(buf) else b""
            new_fx = keep_bytes + b"".join(_pack_effect(fx) for fx in effects)
            buf = buf[:fx_off] + new_fx
            struct.pack_into("<IHH", buf, 0x6A, fx_off, max_ab_fx, len(effects))

    with open(itm_path, "wb") as f:
        f.write(buf)
    rebuild_key()
    return read_item(itm_path)


def new_item(name, base="ruby", item_name=None, desc=None, price=None, weight=None, icon=None, **extra):
    stem = os.path.splitext(os.path.basename(name))[0].lower()
    if len(stem.encode("ascii")) > 8:
        raise ValueError(f"Item ResRef '{stem}' exceeds 8 ASCII chars.")
    base_path = resolve_override_file(base, exts=["itm"])
    if base_path:
        with open(base_path, "rb") as f:
            data = bytearray(f.read())
    else:
        data = bytearray(0x72)
        data[0:8] = b"ITM V1  "
        struct.pack_into("<II", data, 0x64, 0x72, 0x72)
    dest = os.path.join(OVERRIDE_DIR, f"{stem}.itm")
    with open(dest, "wb") as f:
        f.write(data)
    return update_item(dest, item_name=item_name or stem.title(), desc=desc or f"Item: {stem}", price=price or 10, weight=weight or 1, icon=icon or "ruby32", **extra)


def delete_item(name):
    p = resolve_override_file(name, exts=["itm"])
    if not p or not os.path.exists(p):
        raise FileNotFoundError(f"Item not found: {name}")
    os.remove(p)
    rebuild_key()
    return {"ok": True}


# --- SPELL BLUEPRINTS (.spl V1) ---

def list_spells():
    files = sorted(f for f in os.listdir(OVERRIDE_DIR) if f.lower().endswith(".spl"))
    return [read_spell(os.path.join(OVERRIDE_DIR, fn)) for fn in files]


def read_spell(spl_path):
    with open(spl_path, "rb") as f:
        d = f.read()
    if d[:8] != b"SPL V1  ":
        raise ValueError(f"Unsupported SPL version in {spl_path}: {d[:8]!r}")
    unid_ref, id_ref = struct.unpack("<II", d[8:16])
    stype, excl, priest = struct.unpack("<HHH", d[0x1C:0x22])
    school = struct.unpack("<H", d[0x25:0x27])[0]
    level = struct.unpack("<I", d[0x34:0x38])[0]
    icon = _read_resref(d, 0x3A)
    unid_desc, id_desc = struct.unpack("<II", d[0x50:0x58])
    ext_off, ext_cnt, fx_off = struct.unpack("<IHI", d[0x64:0x6E])

    target, sp_range, cast_time = 5, 0, 1
    if ext_cnt >= 1 and ext_off + 40 <= len(d):
        target = d[ext_off + 0x0C]
        sp_range = struct.unpack("<H", d[ext_off + 0x0E : ext_off + 0x10])[0]
        cast_time = struct.unpack("<H", d[ext_off + 0x12 : ext_off + 0x14])[0]
        fx_cnt, fx_idx = struct.unpack("<HH", d[ext_off + 0x1E : ext_off + 0x22])
    else:
        fx_cnt, fx_idx = 0, 0

    effects = _unpack_effects(d, fx_off, fx_idx, fx_cnt)
    opcode, p1, p2 = 17, 10, 0
    if effects:
        opcode = effects[0]["opcode"]
        p1 = effects[0]["param1"]
        p2 = effects[0]["param2"]

    return {
        "file": os.path.basename(spl_path),
        "path": spl_path,
        "name": get_string(id_ref) or get_string(unid_ref) or "",
        "desc": get_string(id_desc) or get_string(unid_desc) or "",
        "spell_type": stype,
        "school": school,
        "level": level,
        "icon": icon,
        "target": target,
        "range": sp_range,
        "casting_time": cast_time,
        "opcode": opcode,
        "param1": p1,
        "param2": p2,
        "effects": effects,
    }


def _build_spl_bytes(name_ref, desc_ref, spell_type=4, level=1, school=0, icon="RUBY32", target=5, sp_range=30, cast_time=1, opcode=17, param1=15, param2=0, effects=None):
    hdr = bytearray(0x72)
    hdr[0:8] = b"SPL V1  "
    struct.pack_into("<II", hdr, 0x08, name_ref, name_ref)
    struct.pack_into("<H", hdr, 0x1C, int(spell_type))
    struct.pack_into("<H", hdr, 0x25, int(school))
    struct.pack_into("<I", hdr, 0x34, max(1, int(level)))
    _write_resref(hdr, 0x3A, icon.upper())
    struct.pack_into("<II", hdr, 0x50, desc_ref, desc_ref)
    ext_off = 0x72
    fx_off = ext_off + 40
    struct.pack_into("<IH IHH", hdr, 0x64, ext_off, 1, fx_off, 0, 0)

    fx_list = list(effects) if effects else [{"opcode": opcode, "target": 2, "power": 0, "param1": param1, "param2": param2, "timing": 1, "duration": 0, "prob1": 100, "resref": ""}]

    ext = bytearray(40)
    ext[0x00] = 1
    ext[0x0C] = int(target) & 0xFF
    struct.pack_into("<H", ext, 0x0E, int(sp_range))
    struct.pack_into("<H", ext, 0x10, 1)
    struct.pack_into("<H", ext, 0x12, int(cast_time))
    struct.pack_into("<HHH", ext, 0x1E, len(fx_list), 0, 1)
    struct.pack_into("<H", ext, 0x26, 1)

    fx_bytes = b"".join(_pack_effect(fx) for fx in fx_list)
    return bytes(hdr) + bytes(ext) + fx_bytes


def new_spell(name, spell_name=None, desc=None, spell_type=4, level=1, icon="RUBY32", target=5, sp_range=30, cast_time=1, opcode=17, param1=15, param2=0, effects=None):
    stem = os.path.splitext(os.path.basename(name))[0].lower()
    if len(stem.encode("ascii")) > 8:
        raise ValueError(f"Spell ResRef '{stem}' exceeds 8 ASCII chars.")
    nref = add_string(spell_name or stem.title(), reuse_existing=True)
    dref = add_string(desc or f"Spell effect ({stem})", reuse_existing=True)
    dest = os.path.join(OVERRIDE_DIR, f"{stem}.spl")
    with open(dest, "wb") as f:
        f.write(_build_spl_bytes(nref, dref, spell_type=spell_type, level=level, icon=icon, target=target, sp_range=sp_range, cast_time=cast_time, opcode=opcode, param1=param1, param2=param2, effects=effects))
    rebuild_key()
    return read_spell(dest)


def update_spell(name, spell_name=None, desc=None, spell_type=4, level=1, icon="RUBY32", target=5, sp_range=30, cast_time=1, opcode=17, param1=15, param2=0, effects=None):
    p = resolve_override_file(name, exts=["spl"])
    if not p:
        raise FileNotFoundError(f"Spell not found: {name}")
    cur = read_spell(p)
    nref = add_string(spell_name if spell_name is not None else cur["name"], reuse_existing=True)
    dref = add_string(desc if desc is not None else cur["desc"], reuse_existing=True)
    with open(p, "wb") as f:
        f.write(_build_spl_bytes(nref, dref, spell_type=spell_type, level=level, icon=icon, target=target, sp_range=sp_range, cast_time=cast_time, opcode=opcode, param1=param1, param2=param2, effects=effects if effects is not None else cur.get("effects")))
    rebuild_key()
    return read_spell(p)


def delete_spell(name):
    p = resolve_override_file(name, exts=["spl"])
    if not p:
        raise FileNotFoundError(f"Spell not found: {name}")
    os.remove(p)
    rebuild_key()
    return {"ok": True}


# --- STORE / MERCHANT BLUEPRINTS (.sto V1.0) ---

def list_stores():
    files = sorted(f for f in os.listdir(OVERRIDE_DIR) if f.lower().endswith(".sto"))
    return [read_store(os.path.join(OVERRIDE_DIR, fn)) for fn in files]


def read_store(sto_path):
    with open(sto_path, "rb") as f:
        d = f.read()
    if d[:8] != b"STORV1.0":
        raise ValueError(f"Unsupported STO version in {sto_path}: {d[:8]!r}")
    stype, name_ref, flags, sell_m, buy_m, dep, steal_f, cap = struct.unpack("<IIIIIIHH", d[0x08:0x24])
    cat_off, cat_cnt, itm_off, itm_cnt, lore, id_price = struct.unpack("<IIIIII", d[0x2C:0x44])
    items = []
    for i in range(itm_cnt):
        p = itm_off + i * 28
        if p + 28 <= len(d):
            res = _read_resref(d, p)
            exp, c1, c2, c3, iflags, stock, inf = struct.unpack("<HHHHIII", d[p + 8 : p + 28])
            items.append({"resref": res, "stock": stock, "infinite": bool(inf)})
    return {
        "file": os.path.basename(sto_path),
        "path": sto_path,
        "type": stype,
        "name": get_string(name_ref) or "",
        "flags": flags,
        "sell_markup": sell_m,
        "buy_markup": buy_m,
        "depreciation": dep,
        "steal_fail": steal_f,
        "capacity": cap,
        "lore": lore,
        "id_price": id_price,
        "items": items,
    }


def _build_sto_bytes(name_ref, stype=0, flags=7, sell_m=120, buy_m=60, dep=10, steal_f=30, cap=10, lore=10, id_price=25, items=None):
    hdr = bytearray(0x9C)
    hdr[0:8] = b"STORV1.0"
    items = items or []
    cats_off = 0x9C
    cats = struct.pack("<II", 0, 2)  # Books/misc + Potions/gems purchased
    itm_off = cats_off + len(cats)
    itm_blob = bytearray()
    for it in items:
        rec = bytearray(28)
        _write_resref(rec, 0, it.get("resref", "").upper())
        struct.pack_into("<HHHHIII", rec, 8, 0, 1, 0, 0, 1, int(it.get("stock", 3)), 1 if it.get("infinite") else 0)
        itm_blob.extend(rec)
    tail_off = itm_off + len(itm_blob)

    struct.pack_into("<IIIIIIHH", hdr, 0x08, int(stype), int(name_ref), int(flags), int(sell_m), int(buy_m), int(dep), int(steal_f), int(cap))
    struct.pack_into("<IIIIII", hdr, 0x2C, cats_off, 2, itm_off, len(items), int(lore), int(id_price))
    struct.pack_into("<II", hdr, 0x4C, tail_off, 0)
    struct.pack_into("<II", hdr, 0x70, tail_off, 0)
    return bytes(hdr) + cats + bytes(itm_blob)


def new_store(name, store_name=None, stype=0, sell_markup=120, buy_markup=60, items=None):
    stem = os.path.splitext(os.path.basename(name))[0].lower()
    if len(stem.encode("ascii")) > 8:
        raise ValueError(f"Store ResRef '{stem}' exceeds 8 ASCII chars.")
    nref = add_string(store_name or f"{stem.title()} Goods", reuse_existing=True)
    dest = os.path.join(OVERRIDE_DIR, f"{stem}.sto")
    with open(dest, "wb") as f:
        f.write(_build_sto_bytes(nref, stype=stype, sell_m=sell_markup, buy_m=buy_markup, items=items))
    rebuild_key()
    return read_store(dest)


def update_store(name, store_name=None, stype=0, sell_markup=120, buy_markup=60, lore=10, id_price=25, items=None):
    p = resolve_override_file(name, exts=["sto"])
    if not p:
        raise FileNotFoundError(f"Store not found: {name}")
    cur = read_store(p)
    nref = add_string(store_name if store_name is not None else cur["name"], reuse_existing=True)
    with open(p, "wb") as f:
        f.write(_build_sto_bytes(nref, stype=stype, sell_m=sell_markup, buy_m=buy_markup, lore=lore, id_price=id_price, items=items if items is not None else cur["items"]))
    rebuild_key()
    return read_store(p)


def delete_store(name):
    p = resolve_override_file(name, exts=["sto"])
    if not p:
        raise FileNotFoundError(f"Store not found: {name}")
    os.remove(p)
    rebuild_key()
    return {"ok": True}


# --- WORLDMAP (.wmp V1.0) ---

def read_worldmap():
    wmp_path = resolve_override_file("worldmap.wmp")
    if not wmp_path:
        return {"areas": []}
    with open(wmp_path, "rb") as f:
        d = f.read()
    if d[:8] != b"WMAPV1.0":
        return {"areas": []}
    wmoff = struct.unpack("<I", d[12:16])[0]
    acnt, aoff, loff, lcnt = struct.unpack("<IIII", d[wmoff + 32 : wmoff + 48])
    areas = []
    for i in range(acnt):
        b = aoff + i * 240
        res = _read_resref(d, b)
        short = _read_resref(d, b + 8)
        lname = _read_var(d, b + 16)
        flags, seq, x, y, cap_ref, tip_ref = struct.unpack("<IIIIII", d[b + 48 : b + 72])
        loadscr = _read_resref(d, b + 72)
        areas.append({
            "index": i,
            "resref": res,
            "short": short,
            "long_name": lname,
            "flags": flags,
            "icon_seq": seq,
            "x": x,
            "y": y,
            "caption_ref": cap_ref,
            "caption": get_string(cap_ref) or "",
            "tooltip_ref": tip_ref,
            "tooltip": get_string(tip_ref) or "",
            "loadscreen": loadscr,
        })
    return {"path": wmp_path, "areas": areas}


def update_worldmap_area(index, resref, long_name="", caption="", x=100, y=100, icon_seq=0, flags=7):
    wmp_path = resolve_override_file("worldmap.wmp")
    if not wmp_path:
        raise FileNotFoundError("worldmap.wmp not found")
    with open(wmp_path, "rb") as f:
        buf = bytearray(f.read())
    wmoff = struct.unpack("<I", buf[12:16])[0]
    acnt, aoff = struct.unpack("<II", buf[wmoff + 32 : wmoff + 40])
    idx = int(index)
    if idx < 0 or idx >= acnt:
        raise IndexError("Worldmap area index out of range")
    b = aoff + idx * 240
    _write_resref(buf, b, resref.upper())
    _write_resref(buf, b + 8, resref.upper())
    _write_var(buf, b + 16, long_name or resref.upper())
    cap_ref = add_string(caption or long_name or resref.upper(), reuse_existing=True)
    struct.pack_into("<IIIIII", buf, b + 48, int(flags), int(icon_seq), int(x), int(y), cap_ref, cap_ref)
    with open(wmp_path, "wb") as f:
        f.write(buf)
    rebuild_key()
    return read_worldmap()


# --- 2DA & IDS RULES TABLES ---

def list_tables(include_ids=True):
    exts = (".2da", ".ids") if include_ids else (".2da",)
    return sorted(f for f in os.listdir(OVERRIDE_DIR) if f.lower().endswith(exts))


def show_table(name):
    path = resolve_override_file(name, exts=["2da", "ids"])
    if not path:
        raise FileNotFoundError(f"Table not found: {name}")
    with open(path, "r", encoding="utf-8", errors="replace") as f:
        return path, f.read()


def _parse_2da(path):
    with open(path, "r", encoding="utf-8", errors="replace") as f:
        lines = [ln.rstrip("\r\n") for ln in f]
    if path.lower().endswith(".ids"):
        hdr = [lines[0]] if lines and lines[0].upper().startswith("IDS") else ["IDS V1.0"]
        cols = ["SYMBOL"]
        rows = []
        for ln in lines:
            s = ln.strip()
            if not s or s.startswith("#") or s.upper().startswith("IDS"):
                continue
            parts = s.split(None, 1)
            if len(parts) == 2:
                rows.append((parts[0], [parts[1]]))
        return hdr, cols, rows

    if len(lines) < 3:
        raise ValueError(f"Malformed 2DA file: {path}")
    header_lines = lines[:2]
    cols = lines[2].split()
    rows = []
    for ln in lines[3:]:
        if not ln.strip() or ln.strip().startswith("#"):
            continue
        parts = ln.split()
        rows.append((parts[0], parts[1:]))
    return header_lines, cols, rows


def _write_2da(path, header_lines, cols, rows):
    if path.lower().endswith(".ids"):
        out = [header_lines[0] if header_lines else "IDS V1.0"]
        for rname, vals in rows:
            sym = vals[0] if vals else ""
            out.append(f"{rname} {sym}".strip())
        with open(path, "w", encoding="utf-8") as f:
            f.write("\n".join(out) + "\n")
        return

    col_w = 10
    for c in cols:
        col_w = max(col_w, len(c) + 2)
    for _, vals in rows:
        for v in vals:
            col_w = max(col_w, len(v) + 2)
    row_w = max([20] + [len(r) + 2 for r, _ in rows])
    out = list(header_lines)
    out.append(" " * row_w + "".join(c.ljust(col_w) for c in cols))
    for rname, vals in rows:
        out.append(rname.ljust(row_w) + "".join(v.ljust(col_w) for v in vals))
    with open(path, "w", encoding="utf-8") as f:
        f.write("\n".join(out) + "\n")


def get_table_cell(name, row_name, col_name):
    path = resolve_override_file(name, exts=["2da", "ids"])
    if not path:
        raise FileNotFoundError(f"Table not found: {name}")
    _, cols, rows = _parse_2da(path)
    col_idx = next((i for i, c in enumerate(cols) if c.lower() == col_name.lower()), None)
    if col_idx is None:
        raise KeyError(f"Column '{col_name}' not found in {name}")
    for rname, vals in rows:
        if rname.lower() == row_name.lower():
            return vals[col_idx] if col_idx < len(vals) else ""
    raise KeyError(f"Row '{row_name}' not found in {name}")


def set_table_cell(name, row_name, col_name, value):
    path = resolve_override_file(name, exts=["2da", "ids"])
    if not path:
        raise FileNotFoundError(f"Table not found: {name}")
    hdr, cols, rows = _parse_2da(path)
    col_idx = next((i for i, c in enumerate(cols) if c.lower() == col_name.lower()), None)
    if col_idx is None:
        raise KeyError(f"Column '{col_name}' not found in {name}")
    updated = False
    for r_i, (rname, vals) in enumerate(rows):
        if rname.lower() == row_name.lower():
            while len(vals) <= col_idx:
                vals.append("*")
            vals[col_idx] = str(value)
            rows[r_i] = (rname, vals)
            updated = True
            break
    if not updated:
        raise KeyError(f"Row '{row_name}' not found in {name}")
    _write_2da(path, hdr, cols, rows)
    return path


def edit_table(name, editor=None):
    path = resolve_override_file(name, exts=["2da", "ids"])
    if not path:
        raise FileNotFoundError(f"Table not found: {name}")
    open_in_editor(path, editor=editor)
    return path
