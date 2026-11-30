"""Conversation Editor, .D <-> binary DLG V1.0 compiler/decompiler, and tree viewer."""

import os
import re
import struct

from . import OVERRIDE_DIR, SOURCE_DIR, open_in_editor, resolve_override_file
from .key_mgr import rebuild_key
from .tlk_mgr import add_string, get_string, read_tlk

DLG_FLAG_TEXT = 1 << 0
DLG_FLAG_TRIGGER = 1 << 1
DLG_FLAG_ACTION = 1 << 2
DLG_FLAG_EXIT = 1 << 3
DLG_FLAG_JOURNAL = 1 << 4


def _read_str_table(data, table_off, count):
    items = []
    for i in range(count):
        off, length = struct.unpack("<II", data[table_off + i * 8 : table_off + (i + 1) * 8])
        raw = data[off : off + length].decode("utf-8", errors="replace")
        items.append(raw)
    return items


def read_dlg(dlg_path):
    """Parse a binary DLG V1.0 file into structured Python dicts."""
    with open(dlg_path, "rb") as f:
        data = f.read()
    sig, sc, so, tc, to, sto, stc, tto, ttc, ao, ac, flags = struct.unpack("<8sIIIIIIIIIII", data[:52])
    if sig != b"DLG V1.0":
        raise ValueError(f"Unsupported DLG signature in {dlg_path}: {sig!r}")

    state_triggers = _read_str_table(data, sto, stc)
    trans_triggers = _read_str_table(data, tto, ttc)
    actions = _read_str_table(data, ao, ac)

    transitions = []
    for i in range(tc):
        base = to + i * 32
        t_flags, txt_ref, jrn_ref, trg_idx, act_idx, next_dlg_raw, next_state = struct.unpack(
            "<IIIII8sI", data[base : base + 32]
        )
        next_dlg = next_dlg_raw.split(b"\x00", 1)[0].decode("ascii", errors="replace")
        transitions.append(
            {
                "flags": t_flags,
                "text_ref": txt_ref if (t_flags & DLG_FLAG_TEXT) else None,
                "journal_ref": jrn_ref if (t_flags & DLG_FLAG_JOURNAL) else None,
                "condition": trans_triggers[trg_idx] if (t_flags & DLG_FLAG_TRIGGER) and trg_idx < len(trans_triggers) else "",
                "action": actions[act_idx] if (t_flags & DLG_FLAG_ACTION) and act_idx < len(actions) else "",
                "exit": bool(t_flags & DLG_FLAG_EXIT),
                "next_dlg": next_dlg,
                "next_state": next_state,
            }
        )

    states = []
    for i in range(sc):
        base = so + i * 16
        strref, first_tr, tr_cnt, trg_idx = struct.unpack("<IIII", data[base : base + 16])
        cond = ""
        if trg_idx != 0xFFFFFFFF and trg_idx < len(state_triggers):
            cond = state_triggers[trg_idx]
        states.append(
            {
                "index": i,
                "strref": strref,
                "condition": cond,
                "transitions": transitions[first_tr : first_tr + tr_cnt],
            }
        )

    return {"flags": flags, "states": states}


def write_dlg(dlg_data, dlg_path):
    """Serialize structured dialog states/transitions to binary DLG V1.0."""
    states = dlg_data["states"]
    flags = int(dlg_data.get("flags", 7))

    flat_transitions = []
    state_triggers = []
    trans_triggers = []
    actions = []

    state_records = []
    for st in states:
        cond = (st.get("condition") or "").strip()
        if cond:
            trg_idx = len(state_triggers)
            state_triggers.append(cond)
        else:
            trg_idx = 0xFFFFFFFF

        first_tr = len(flat_transitions)
        st_trans = st.get("transitions", [])
        for tr in st_trans:
            t_flags = 0
            txt_ref = 0xFFFFFFFF
            jrn_ref = 0xFFFFFFFF
            t_trg_idx = 0
            t_act_idx = 0

            if tr.get("text_ref") is not None:
                t_flags |= DLG_FLAG_TEXT
                txt_ref = int(tr["text_ref"])
            if tr.get("journal_ref") is not None:
                t_flags |= DLG_FLAG_JOURNAL
                jrn_ref = int(tr["journal_ref"])
            t_cond = (tr.get("condition") or "").strip()
            if t_cond:
                t_flags |= DLG_FLAG_TRIGGER
                t_trg_idx = len(trans_triggers)
                trans_triggers.append(t_cond)
            t_act = (tr.get("action") or "").strip()
            if t_act:
                t_flags |= DLG_FLAG_ACTION
                t_act_idx = len(actions)
                actions.append(t_act)
            if tr.get("exit", False):
                t_flags |= DLG_FLAG_EXIT
                next_dlg = b"\x00" * 8
                next_state = 0
            else:
                nd = (tr.get("next_dlg") or "").encode("ascii", errors="ignore")[:8]
                next_dlg = nd + b"\x00" * (8 - len(nd))
                next_state = int(tr.get("next_state", 0))

            flat_transitions.append((t_flags, txt_ref, jrn_ref, t_trg_idx, t_act_idx, next_dlg, next_state))

        state_records.append((int(st["strref"]), first_tr, len(st_trans), trg_idx))

    so = 52
    to = so + len(state_records) * 16
    sto = to + len(flat_transitions) * 32
    tto = sto + len(state_triggers) * 8
    ao = tto + len(trans_triggers) * 8
    blob_start = ao + len(actions) * 8

    blob = bytearray()

    def _pack_table(items):
        tbl = bytearray()
        for item in items:
            enc = item.encode("utf-8")
            off = blob_start + len(blob)
            blob.extend(enc)
            tbl.extend(struct.pack("<II", off, len(enc)))
        return tbl

    st_tbl = _pack_table(state_triggers)
    tt_tbl = _pack_table(trans_triggers)
    act_tbl = _pack_table(actions)

    header = struct.pack(
        "<8sIIIIIIIIIII",
        b"DLG V1.0",
        len(state_records),
        so,
        len(flat_transitions),
        to,
        sto,
        len(state_triggers),
        tto,
        len(trans_triggers),
        ao,
        len(actions),
        flags,
    )

    out = bytearray(header)
    for rec in state_records:
        out.extend(struct.pack("<IIII", *rec))
    for tr in flat_transitions:
        out.extend(struct.pack("<IIIII8sI", *tr))
    out.extend(st_tbl)
    out.extend(tt_tbl)
    out.extend(act_tbl)
    out.extend(blob)

    with open(dlg_path, "wb") as f:
        f.write(out)


def _strip_d_comments(text):
    text = re.sub(r"//[^\n]*", "", text)
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.DOTALL)
    return text


def _resolve_text_or_strref(token, auto_add=True):
    token = token.strip()
    if token.startswith("#"):
        return int(token[1:].strip())
    if len(token) >= 2 and token[0] == "~" and token[-1] == "~":
        text = token[1:-1]
    elif len(token) >= 2 and token[0] == '"' and token[-1] == '"':
        text = token[1:-1]
    else:
        text = token
    if not auto_add:
        return text
    return add_string(text, reuse_existing=True)


def compile_d_text(d_text, default_owner="DIALOG"):
    """Parse WeiDU-style .D text into a structured dialog dict (auto-registering inline strings in dialog.tlk)."""
    cleaned = _strip_d_comments(d_text)
    begin_m = re.search(r"\bBEGIN\s+~([^~]+)~(?:\s+(\d+))?", cleaned, re.IGNORECASE)
    owner = begin_m.group(1).strip() if begin_m else default_owner
    flags = int(begin_m.group(2)) if (begin_m and begin_m.group(2)) else 7

    state_pattern = re.compile(
        r"\bIF\s+~([^~]*)~\s+THEN\s+BEGIN\s+(\w+)(.*?)\bEND\b",
        re.DOTALL | re.IGNORECASE,
    )

    raw_states = []
    label_to_idx = {}
    for m in state_pattern.finditer(cleaned):
        cond = m.group(1).strip()
        label = m.group(2).strip()
        body = m.group(3)
        idx = len(raw_states)
        label_to_idx[label] = idx
        raw_states.append((cond, label, body))

    if not raw_states:
        raise ValueError("No valid IF ~...~ THEN BEGIN <id> ... END states found in .D file.")

    states = []
    for idx, (cond, _label, body) in enumerate(raw_states):
        say_m = re.search(r"\bSAY\s+(#\d+|~[^~]*~|\"[^\"]*\")", body, re.DOTALL | re.IGNORECASE)
        if not say_m:
            raise ValueError(f"State #{idx} is missing SAY clause.")
        strref = _resolve_text_or_strref(say_m.group(1), auto_add=True)

        transitions = []
        tr_pattern = re.compile(
            r"\bIF\s+~([^~]*)~\s+THEN\s+(?:REPLY\s+(#\d+|~[^~]*~|\"[^\"]*\")\s+)?(?:DO\s+~([^~]*)~\s+)?(?:JOURNAL\s+(#\d+|~[^~]*~)\s+)?(EXIT|GOTO\s+(\w+)|EXTERN\s+~([^~]+)~\s+(\w+))",
            re.DOTALL | re.IGNORECASE,
        )
        for tm in tr_pattern.finditer(body):
            t_cond = tm.group(1).strip()
            reply_tok = tm.group(2)
            t_act = (tm.group(3) or "").strip()
            jrn_tok = tm.group(4)
            target_clause = tm.group(5).strip()
            goto_lbl = tm.group(6)
            ext_dlg = tm.group(7)
            ext_state = tm.group(8)

            text_ref = _resolve_text_or_strref(reply_tok, auto_add=True) if reply_tok else None
            journal_ref = _resolve_text_or_strref(jrn_tok, auto_add=True) if jrn_tok else None

            if target_clause.upper() == "EXIT":
                transitions.append(
                    {
                        "text_ref": text_ref,
                        "journal_ref": journal_ref,
                        "condition": t_cond,
                        "action": t_act,
                        "exit": True,
                        "next_dlg": "",
                        "next_state": 0,
                    }
                )
            elif ext_dlg:
                transitions.append(
                    {
                        "text_ref": text_ref,
                        "journal_ref": journal_ref,
                        "condition": t_cond,
                        "action": t_act,
                        "exit": False,
                        "next_dlg": ext_dlg.strip(),
                        "next_state": int(ext_state),
                    }
                )
            else:
                target_idx = label_to_idx[goto_lbl] if goto_lbl in label_to_idx else int(goto_lbl)
                transitions.append(
                    {
                        "text_ref": text_ref,
                        "journal_ref": journal_ref,
                        "condition": t_cond,
                        "action": t_act,
                        "exit": False,
                        "next_dlg": owner,
                        "next_state": target_idx,
                    }
                )

        states.append({"index": idx, "strref": strref, "condition": cond, "transitions": transitions})

    return {"owner": owner, "flags": flags, "states": states}


def decompile_dlg_to_d_text(dlg_data, owner_name):
    """Render a DLG dict into clean, commented WeiDU-style .D source."""
    _, tlk_entries = read_tlk()

    def _tlk(ref):
        if ref is None:
            return ""
        if 0 <= ref < len(tlk_entries):
            return tlk_entries[ref]["text"].replace("\r", "").replace("\n", " ")
        return f"<MISSING #{ref}>"

    lines = [f"BEGIN ~{owner_name.upper()}~ {dlg_data.get('flags', 7)}", ""]
    for st in dlg_data["states"]:
        lines.append(f"IF ~{st['condition']}~ THEN BEGIN {st['index']}")
        lines.append(f"  SAY #{st['strref']} /* ~{_tlk(st['strref'])}~ */")
        for tr in st["transitions"]:
            parts = [f"  IF ~{tr['condition']}~ THEN"]
            if tr["text_ref"] is not None:
                parts.append(f"REPLY #{tr['text_ref']} /* ~{_tlk(tr['text_ref'])}~ */")
            if tr["action"]:
                parts.append(f"DO ~{tr['action']}~")
            if tr["journal_ref"] is not None:
                parts.append(f"JOURNAL #{tr['journal_ref']}")
            if tr["exit"]:
                parts.append("EXIT")
            elif tr["next_dlg"] and tr["next_dlg"].lower() != owner_name.lower():
                parts.append(f"EXTERN ~{tr['next_dlg']}~ {tr['next_state']}")
            else:
                parts.append(f"GOTO {tr['next_state']}")
            lines.append(" ".join(parts))
        lines.append("END")
        lines.append("")
    return "\n".join(lines)


def format_aurora_tree(dlg_data, owner_name):
    """Render a Conversation Editor tree view."""
    _, tlk_entries = read_tlk()

    def _tlk(ref):
        if ref is None:
            return ""
        if 0 <= ref < len(tlk_entries):
            return tlk_entries[ref]["text"].replace("\r", "").replace("\n", "\\n")
        return f"<MISSING #{ref}>"

    lines = [
        f"=== CONVERSATION EDITOR: {owner_name.upper()}.DLG ({len(dlg_data['states'])} states) ===",
        "",
    ]
    for st in dlg_data["states"]:
        cond = f"  [Appears When: {st['condition']}]" if st["condition"] else "  [Root/Linked]"
        lines.append(f"[STATE #{st['index']}]{cond}")
        lines.append(f"  [OWNER] (#{st['strref']}): \"{_tlk(st['strref'])}\"")
        for r_idx, tr in enumerate(st["transitions"]):
            reply = f"\"{_tlk(tr['text_ref'])}\" (#{tr['text_ref']})" if tr["text_ref"] is not None else "<CONTINUE>"
            dest = "END DIALOG" if tr["exit"] else (f"EXTERN {tr['next_dlg']}:{tr['next_state']}" if tr["next_dlg"] and tr["next_dlg"].lower() != owner_name.lower() else f"GOTO State #{tr['next_state']}")
            meta = []
            if tr["condition"]:
                meta.append(f"When: {tr['condition']}")
            if tr["action"]:
                meta.append(f"Action: {tr['action']}")
            meta_str = f"  [{' | '.join(meta)}]" if meta else ""
            lines.append(f"    [{r_idx}] [PC] {reply} -> {dest}{meta_str}")
        lines.append("")
    return "\n".join(lines)


def list_dialogs():
    os.makedirs(SOURCE_DIR, exist_ok=True)
    dlgs = sorted(f for f in os.listdir(OVERRIDE_DIR) if f.lower().endswith(".dlg"))
    ds = sorted(f for f in os.listdir(SOURCE_DIR) if f.lower().endswith(".d"))
    rows = []
    for fn in dlgs:
        data = read_dlg(os.path.join(OVERRIDE_DIR, fn))
        tr_cnt = sum(len(s["transitions"]) for s in data["states"])
        rows.append({"file": fn, "states": len(data["states"]), "transitions": tr_cnt})
    return rows, ds


def compile_dialog(name_or_path):
    """Compile a .d source file into game/override/<stem>.dlg and update chitin.key."""
    if os.path.exists(name_or_path):
        d_path = os.path.abspath(name_or_path)
    else:
        stem = os.path.splitext(os.path.basename(name_or_path))[0]
        d_path = os.path.join(SOURCE_DIR, f"{stem}.d")
    if not os.path.exists(d_path):
        raise FileNotFoundError(f".D source not found: {d_path}")
    stem = os.path.splitext(os.path.basename(d_path))[0].lower()
    if len(stem.encode("ascii")) > 8:
        raise ValueError(f"Dialog ResRef '{stem}' exceeds 8 ASCII chars.")
    with open(d_path, "r", encoding="utf-8") as f:
        dlg_data = compile_d_text(f.read(), default_owner=stem.upper())
    dlg_path = os.path.join(OVERRIDE_DIR, f"{stem}.dlg")
    write_dlg(dlg_data, dlg_path)
    key_cnt, _ = rebuild_key()
    return d_path, dlg_path, len(dlg_data["states"]), key_cnt


def decompile_dialog(name_or_path, out_path=None):
    """Decompile game/override/<stem>.dlg to game/override/source/<stem>.d."""
    if os.path.exists(name_or_path):
        dlg_path = os.path.abspath(name_or_path)
    else:
        dlg_path = resolve_override_file(name_or_path, exts=["dlg"])
    if not dlg_path or not os.path.exists(dlg_path):
        raise FileNotFoundError(f"DLG not found: {name_or_path}")
    stem = os.path.splitext(os.path.basename(dlg_path))[0].lower()
    os.makedirs(SOURCE_DIR, exist_ok=True)
    d_path = out_path or os.path.join(SOURCE_DIR, f"{stem}.d")
    dlg_data = read_dlg(dlg_path)
    with open(d_path, "w", encoding="utf-8") as f:
        f.write(decompile_dlg_to_d_text(dlg_data, stem))
    return dlg_path, d_path


D_TEMPLATES = {
    "npc": """BEGIN ~{OWNER}~ 7

IF ~True()~ THEN BEGIN 0
  SAY ~Greetings, traveler. What brings you to this place?~
  IF ~~ THEN REPLY ~Just passing through.~ GOTO 1
  IF ~~ THEN REPLY ~Farewell.~ EXIT
END

IF ~~ THEN BEGIN 1
  SAY ~Keep your wits sharp and watch the roads ahead.~
  IF ~~ THEN REPLY ~Thank you.~ EXIT
END
""",
    "merchant": """BEGIN ~{OWNER}~ 7

IF ~True()~ THEN BEGIN 0
  SAY ~Welcome! Browse my supplies whenever you need provisions.~
  IF ~~ THEN REPLY ~Show me what you have for sale.~ DO ~StartStore("{stem}",LastTalkedToBy)~ EXIT
  IF ~~ THEN REPLY ~Maybe later.~ EXIT
END
""",
    "quest": """BEGIN ~{OWNER}~ 7

IF ~Global("{stem}_quest","GLOBAL",0)~ THEN BEGIN 0
  SAY ~I have an urgent task for someone capable.~
  IF ~~ THEN REPLY ~Tell me what needs to be done.~ DO ~SetGlobal("{stem}_quest","GLOBAL",1)~ GOTO 1
  IF ~~ THEN REPLY ~Not right now.~ EXIT
END

IF ~Global("{stem}_quest","GLOBAL",1)~ THEN BEGIN 1
  SAY ~Recover the lost emblem and return to me.~
  IF ~~ THEN REPLY ~Consider it done.~ EXIT
END
""",
    "branching": """BEGIN ~{OWNER}~ 7

IF ~Global("{stem}_met","GLOBAL",0)~ THEN BEGIN 0
  SAY ~You seem new around here.~
  IF ~~ THEN REPLY ~Who are you?~ DO ~SetGlobal("{stem}_met","GLOBAL",1)~ GOTO 1
  IF ~~ THEN REPLY ~Excuse me.~ EXIT
END

IF ~Global("{stem}_met","GLOBAL",1)~ THEN BEGIN 1
  SAY ~Someone watching over this district.~
  IF ~~ THEN REPLY ~Understood.~ EXIT
END
""",
}


def compile_d_text_to_file(d_text, owner_name):
    """Compile raw WeiDU .D source text directly into OVERRIDE_DIR/<owner>.dlg and save .d."""
    stem = os.path.splitext(os.path.basename(owner_name))[0].lower()
    os.makedirs(SOURCE_DIR, exist_ok=True)
    d_path = os.path.join(SOURCE_DIR, f"{stem}.d")
    with open(d_path, "w", encoding="utf-8") as f:
        f.write(d_text)
    dlg_data = compile_d_text(d_text, default_owner=stem.upper())
    dlg_path = os.path.join(OVERRIDE_DIR, f"{stem}.dlg")
    write_dlg(dlg_data, dlg_path)
    key_cnt, _ = rebuild_key()
    return d_path, dlg_path, len(dlg_data["states"]), key_cnt


def new_dialog(name, template="npc", edit=False, editor=None):
    stem = os.path.splitext(os.path.basename(name))[0].lower()
    if len(stem.encode("ascii")) > 8:
        raise ValueError(f"Dialog ResRef '{stem}' must be <= 8 ASCII characters.")
    os.makedirs(SOURCE_DIR, exist_ok=True)
    d_path = os.path.join(SOURCE_DIR, f"{stem}.d")
    tpl = D_TEMPLATES.get(template, D_TEMPLATES["npc"])
    with open(d_path, "w", encoding="utf-8") as f:
        f.write(tpl.format(OWNER=stem.upper(), stem=stem))
    if edit:
        open_in_editor(d_path, editor=editor)
    return compile_dialog(d_path)


def edit_dialog(name, editor=None):
    stem = os.path.splitext(os.path.basename(name))[0].lower()
    d_path = os.path.join(SOURCE_DIR, f"{stem}.d")
    if not os.path.exists(d_path):
        decompile_dialog(stem, out_path=d_path)
    open_in_editor(d_path, editor=editor)
    return compile_dialog(d_path)


def add_state_to_dialog(name, say_text, condition=""):
    dlg_path = resolve_override_file(name, exts=["dlg"])
    if not dlg_path:
        raise FileNotFoundError(f"DLG not found: {name}")
    stem = os.path.splitext(os.path.basename(dlg_path))[0].lower()
    dlg_data = read_dlg(dlg_path)
    strref = add_string(say_text, reuse_existing=True)
    new_idx = len(dlg_data["states"])
    dlg_data["states"].append({"index": new_idx, "strref": strref, "condition": condition, "transitions": []})
    write_dlg(dlg_data, dlg_path)
    decompile_dialog(dlg_path)
    rebuild_key()
    return new_idx, strref


def add_reply_to_dialog(name, state_idx, reply_text, condition="", action="", goto_state=None, is_exit=False):
    dlg_path = resolve_override_file(name, exts=["dlg"])
    if not dlg_path:
        raise FileNotFoundError(f"DLG not found: {name}")
    stem = os.path.splitext(os.path.basename(dlg_path))[0].lower()
    dlg_data = read_dlg(dlg_path)
    if not (0 <= state_idx < len(dlg_data["states"])):
        raise IndexError(f"State #{state_idx} out of bounds.")
    text_ref = add_string(reply_text, reuse_existing=True) if reply_text is not None else None
    dlg_data["states"][state_idx]["transitions"].append(
        {
            "text_ref": text_ref,
            "journal_ref": None,
            "condition": condition,
            "action": action,
            "exit": bool(is_exit or goto_state is None),
            "next_dlg": "" if (is_exit or goto_state is None) else stem.upper(),
            "next_state": 0 if (is_exit or goto_state is None) else int(goto_state),
        }
    )
    write_dlg(dlg_data, dlg_path)
    decompile_dialog(dlg_path)
    rebuild_key()
    return state_idx, text_ref
