"""Infinity Engine TLK V1 string table reader/writer for game/dialog.tlk."""

import struct
from . import TLK_PATH


def read_tlk(tlk_path=TLK_PATH):
    """Return (lang_id, list of entry dicts) from dialog.tlk."""
    with open(tlk_path, "rb") as f:
        sig, ver, lang, count, str_offset = struct.unpack("<4s4sHII", f.read(18))
        if sig != b"TLK " or ver != b"V1  ":
            raise ValueError(f"Unsupported TLK header: {sig!r} {ver!r}")
        entries = []
        for idx in range(count):
            f.seek(18 + idx * 26)
            flags, sound, vol, pitch, soff, slen = struct.unpack("<H8sIIII", f.read(26))
            f.seek(str_offset + soff)
            text = f.read(slen).decode("utf-8", errors="replace")
            entries.append(
                {
                    "flags": flags,
                    "sound": sound.split(b"\x00", 1)[0].decode("ascii", errors="replace"),
                    "volume": vol,
                    "pitch": pitch,
                    "text": text,
                }
            )
    return lang, entries


def write_tlk(lang, entries, tlk_path=TLK_PATH):
    """Write (lang_id, entries) back to dialog.tlk in TLK V1 format."""
    count = len(entries)
    str_offset = 18 + count * 26
    blob = bytearray()
    table = bytearray()
    for entry in entries:
        encoded = entry["text"].encode("utf-8")
        soff = len(blob)
        slen = len(encoded)
        blob.extend(encoded)
        sound_raw = entry.get("sound", "").encode("ascii", errors="ignore")[:8]
        sound_padded = sound_raw + b"\x00" * (8 - len(sound_raw))
        table.extend(
            struct.pack(
                "<H8sIIII",
                int(entry.get("flags", 1)),
                sound_padded,
                int(entry.get("volume", 0)),
                int(entry.get("pitch", 0)),
                soff,
                slen,
            )
        )
    with open(tlk_path, "wb") as f:
        f.write(struct.pack("<4s4sHII", b"TLK ", b"V1  ", lang, count, str_offset))
        f.write(table)
        f.write(blob)


def get_string(strref, tlk_path=TLK_PATH):
    """Get a single string by StrRef (returns None if out of bounds)."""
    _, entries = read_tlk(tlk_path)
    if 0 <= strref < len(entries):
        return entries[strref]["text"]
    return None


def set_string(strref, text, sound=None, tlk_path=TLK_PATH):
    """Update an existing StrRef in dialog.tlk."""
    lang, entries = read_tlk(tlk_path)
    if not (0 <= strref < len(entries)):
        raise IndexError(f"StrRef #{strref} out of range (0..{len(entries)-1})")
    entries[strref]["text"] = text
    if sound is not None:
        entries[strref]["sound"] = sound[:8]
    write_tlk(lang, entries, tlk_path)
    return strref


def add_string(text, sound="", reuse_existing=False, tlk_path=TLK_PATH):
    """Append a new string (or reuse matching text if reuse_existing=True) and return StrRef."""
    lang, entries = read_tlk(tlk_path)
    if reuse_existing:
        for idx, entry in enumerate(entries):
            if entry["text"] == text and entry["sound"] == sound[:8]:
                return idx
    new_idx = len(entries)
    entries.append(
        {
            "flags": 1 | (2 if sound else 0),
            "sound": sound[:8],
            "volume": 0,
            "pitch": 0,
            "text": text,
        }
    )
    write_tlk(lang, entries, tlk_path)
    return new_idx


def list_strings(search=None, start=0, limit=50, tlk_path=TLK_PATH):
    """List or search StrRefs in dialog.tlk."""
    _, entries = read_tlk(tlk_path)
    matches = []
    q = search.lower() if search else None
    for idx in range(max(0, start), len(entries)):
        txt = entries[idx]["text"]
        if q and q not in txt.lower():
            continue
        matches.append((idx, txt, entries[idx]["sound"]))
        if limit and len(matches) >= limit:
            break
    return len(entries), matches
