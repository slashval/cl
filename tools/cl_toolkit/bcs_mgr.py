"""Script Editor, IDS Function Browser, and BAF <-> BCS Compiler/Decompiler."""

import os
import py_compile
import re
import tempfile

from . import GUISCRIPTS_DIR, OVERRIDE_DIR, SOURCE_DIR, open_in_editor, resolve_override_file
from .key_mgr import rebuild_key


def _parse_ids_file(path):
    """Parse an Infinity Engine .ids file into {id_int: (name, params_list)} and {lower_name: (id_int, params_list)}."""
    by_id = {}
    by_name = {}
    if not path or not os.path.exists(path):
        return by_id, by_name
    with open(path, "r", encoding="utf-8", errors="replace") as f:
        for raw in f:
            line = raw.strip()
            if not line or line.startswith("#") or line.upper().startswith("IDS "):
                continue
            parts = line.split(None, 1)
            if len(parts) < 2:
                continue
            try:
                num = int(parts[0], 0)
            except ValueError:
                continue
            sig = parts[1].strip()
            if "(" in sig and sig.endswith(")"):
                name, pstr = sig.split("(", 1)
                pstr = pstr[:-1].strip()
                params = [p.strip() for p in pstr.split(",") if p.strip()] if pstr else []
            else:
                name = sig
                params = []
            by_id[num & 0x3FFF] = (name, params)
            by_name[name.lower()] = (num, params, name)
    return by_id, by_name


class IDSRegistry:
    """Loaded action.ids, trigger.ids, and object.ids tables."""

    def __init__(self):
        self.act_by_id, self.act_by_name = _parse_ids_file(resolve_override_file("action.ids"))
        self.trg_by_id, self.trg_by_name = _parse_ids_file(resolve_override_file("trigger.ids"))
        self.obj_by_id, self.obj_by_name = _parse_ids_file(resolve_override_file("object.ids"))


def _split_args(arg_str):
    """Split comma-separated arguments respecting quotes and brackets."""
    args = []
    cur = []
    in_quotes = False
    depth = 0
    for ch in arg_str:
        if ch == '"' and (not cur or cur[-1] != "\\"):
            in_quotes = not in_quotes
            cur.append(ch)
        elif not in_quotes:
            if ch in "([":
                depth += 1
                cur.append(ch)
            elif ch in ")]":
                depth = max(0, depth - 1)
                cur.append(ch)
            elif ch == "," and depth == 0:
                token = "".join(cur).strip()
                if token:
                    args.append(token)
                cur = []
            else:
                cur.append(ch)
        else:
            cur.append(ch)
    tail = "".join(cur).strip()
    if tail:
        args.append(tail)
    return args


def _strip_comments(text):
    """Strip // line comments and /* ... */ block comments while respecting strings."""
    out = []
    i = 0
    n = len(text)
    in_quotes = False
    while i < n:
        ch = text[i]
        if ch == '"':
            in_quotes = not in_quotes
            out.append(ch)
            i += 1
        elif not in_quotes and text.startswith("//", i):
            while i < n and text[i] != "\n":
                i += 1
        elif not in_quotes and text.startswith("/*", i):
            end = text.find("*/", i + 2)
            i = n if end == -1 else end + 2
        else:
            out.append(ch)
            i += 1
    return "".join(out)


def _encode_object(expr, ids):
    """Encode a BAF object expression (e.g., Player1, [ANYONE], "scriptname") into an OB line."""
    expr = expr.strip()
    fields = [0] * 12
    name = ""
    if not expr or expr.upper() == "[ANYONE]":
        pass
    elif expr.startswith('"') and expr.endswith('"'):
        name = expr[1:-1]
    elif expr.startswith("[") and expr.endswith("]"):
        inner = expr[1:-1].strip()
        parts = [p.strip() for p in inner.split(".")]
        for idx, part in enumerate(parts[:7]):
            try:
                fields[idx] = int(part, 0)
            except ValueError:
                pass
    elif expr.lower() in ids.obj_by_name:
        obj_id, _, _ = ids.obj_by_name[expr.lower()]
        fields[7] = obj_id
    else:
        name = expr
    return " ".join(str(v) for v in fields) + f' "{name}"OB'


def _decode_object(line, ids):
    """Decode a BCS OB line back into a readable BAF object expression."""
    line = line.strip()
    if line.endswith("OB"):
        line = line[:-2]
    m = re.match(r'^([-\d\s]+)\s*"([^"]*)"\s*$', line)
    if not m:
        return ""
    nums = [int(x) for x in m.group(1).split()]
    name = m.group(2)
    if name:
        return f'"{name}"'
    if len(nums) >= 8 and nums[7] != 0:
        if nums[7] in ids.obj_by_id:
            return ids.obj_by_id[nums[7]][0]
        return f"Object({nums[7]})"
    if any(nums[:7]):
        trimmed = nums[:7]
        while trimmed and trimmed[-1] == 0:
            trimmed.pop()
        return "[" + ".".join(str(x) for x in trimmed) + "]"
    return ""


def _parse_int_or_bool(val):
    v = val.strip().upper()
    if v == "TRUE":
        return 1
    if v == "FALSE":
        return 0
    return int(val.strip(), 0)


def _unquote(val):
    v = val.strip()
    if len(v) >= 2 and v[0] == '"' and v[-1] == '"':
        return v[1:-1]
    return v


def _encode_call(call_str, is_trigger, ids):
    """Encode a single BAF trigger or action call into BCS lines."""
    s = call_str.strip()
    negated = False
    if is_trigger and s.startswith("!"):
        negated = True
        s = s[1:].strip()

    m = re.match(r"^([A-Za-z0-9_]+)\s*\((.*)\)$", s, re.DOTALL)
    if not m:
        raise ValueError(f"Invalid BAF call syntax: {call_str!r}")
    fn_name = m.group(1)
    args = _split_args(m.group(2))

    table = ids.trg_by_name if is_trigger else ids.act_by_name
    if fn_name.lower() not in table:
        raise ValueError(f"Unknown {'trigger' if is_trigger else 'action'}: {fn_name}")
    fn_id, param_specs, _ = table[fn_name.lower()]

    if is_trigger:
        if fn_name.lower() in ("global", "globalgt", "globallt") and len(args) >= 3:
            var_name = _unquote(args[0])
            scope = _unquote(args[1]).upper()
            val = _parse_int_or_bool(args[2])
            s0 = f"{scope}{var_name}"
            flags = 1 if negated else 0
            return ["TR", f'{fn_id} {val} {flags} 0 0 "{s0}" "" OB', _encode_object("", ids), "TR"]

        ints = [0, 0, 0]
        strs = ["", ""]
        obj_expr = ""
        int_i = 0
        str_i = 0
        for spec, arg in zip(param_specs, args):
            ptype = spec.split(":", 1)[0].upper()
            if ptype == "I" and int_i < 3:
                ints[int_i] = _parse_int_or_bool(arg)
                int_i += 1
            elif ptype == "S" and str_i < 2:
                strs[str_i] = _unquote(arg)
                str_i += 1
            elif ptype == "O":
                obj_expr = arg
        flags = 1 if negated else 0
        return [
            "TR",
            f'{fn_id} {ints[0]} {flags} {ints[1]} {ints[2]} "{strs[0]}" "{strs[1]}" OB',
            _encode_object(obj_expr, ids),
            "TR",
        ]

    # Action encoding
    if fn_name.lower() == "setglobal" and len(args) >= 3:
        var_name = _unquote(args[0])
        scope = _unquote(args[1]).upper()
        val = _parse_int_or_bool(args[2])
        s0 = f"{scope}{var_name}"
        null_ob = _encode_object("", ids)
        return ["AC", f"{fn_id}OB", null_ob, "OB", null_ob, "OB", null_ob, f'{val} 0 0 0 0"{s0}" "" AC']

    objs = ["", "", ""]
    ints = [0, 0, 0]
    pt = [0, 0]
    strs = ["", ""]
    int_i = 0
    str_i = 0
    for spec, arg in zip(param_specs, args):
        ptype = spec.split(":", 1)[0].upper()
        if ptype == "O":
            objs[1] = arg
        elif ptype == "I" and int_i < 3:
            ints[int_i] = _parse_int_or_bool(arg)
            int_i += 1
        elif ptype == "S" and str_i < 2:
            strs[str_i] = _unquote(arg)
            str_i += 1
        elif ptype == "P":
            pm = re.match(r"^\[\s*(-?\d+)\s*\.\s*(-?\d+)\s*\]$", arg.strip())
            if pm:
                pt = [int(pm.group(1)), int(pm.group(2))]

    return [
        "AC",
        f"{fn_id}OB",
        _encode_object(objs[0], ids),
        "OB",
        _encode_object(objs[1], ids),
        "OB",
        _encode_object(objs[2], ids),
        f'{ints[0]} {pt[0]} {pt[1]} {ints[1]} {ints[2]}"{strs[0]}" "{strs[1]}" AC',
    ]


def _split_calls(block_text):
    """Split lines of trigger/action calls, respecting parentheses."""
    calls = []
    cur = []
    depth = 0
    in_quotes = False
    for ch in block_text:
        if ch == '"' and (not cur or cur[-1] != "\\"):
            in_quotes = not in_quotes
            cur.append(ch)
        elif not in_quotes:
            if ch == "(":
                depth += 1
                cur.append(ch)
            elif ch == ")":
                depth = max(0, depth - 1)
                cur.append(ch)
                if depth == 0:
                    call = "".join(cur).strip()
                    if call:
                        calls.append(call)
                    cur = []
            elif ch in "\r\n" and depth == 0:
                cur = []
            else:
                cur.append(ch)
        else:
            cur.append(ch)
    return calls


def compile_baf_text(baf_text, ids=None):
    """Compile BAF source text into BCS text."""
    if ids is None:
        ids = IDSRegistry()
    cleaned = _strip_comments(baf_text)
    out = ["SC"]

    pos = 0
    pattern = re.compile(r"\bIF\b(.*?)\bTHEN\b(.*?)\bEND\b", re.DOTALL | re.IGNORECASE)
    for m in pattern.finditer(cleaned):
        cond_text = m.group(1)
        resp_text = m.group(2)
        out.extend(["CR", "CO"])
        for call in _split_calls(cond_text):
            out.extend(_encode_call(call, True, ids))
        out.extend(["CO", "RS"])

        resp_parts = re.split(r"\bRESPONSE\s*#\s*(\d+)", resp_text, flags=re.IGNORECASE)
        # resp_parts: [prefix, weight1, body1, weight2, body2, ...]
        for idx in range(1, len(resp_parts), 2):
            weight = int(resp_parts[idx])
            body = resp_parts[idx + 1] if idx + 1 < len(resp_parts) else ""
            actions = _split_calls(body)
            out.append("RE")
            if actions:
                first_lines = _encode_call(actions[0], False, ids)
                # Replace leading "AC" with "<weight>AC"
                out.append(f"{weight}AC")
                out.extend(first_lines[1:])
                for act in actions[1:]:
                    out.extend(_encode_call(act, False, ids))
            else:
                out.append(str(weight))
            out.append("RE")
        out.extend(["RS", "CR"])
        pos = m.end()

    if pos == 0 and cleaned.strip():
        raise ValueError("No valid IF ... THEN ... END blocks found in BAF.")
    out.append("SC")
    return "\n".join(out) + "\n"


def _split_scope_var(raw):
    for scope in ("GLOBAL", "LOCALS", "MYAREA"):
        if raw.upper().startswith(scope):
            return raw[len(scope):], scope
    return raw, "GLOBAL"


def _format_trigger(fn_id, i0, flags, i1, i2, s0, s1, obj_str, ids):
    prefix = "!" if (flags & 1) else ""
    if fn_id not in ids.trg_by_id:
        return f'{prefix}Trigger_{fn_id}({i0}, "{s0}", "{s1}")'
    name, params = ids.trg_by_id[fn_id]
    if name.lower() in ("global", "globalgt", "globallt"):
        vname, scope = _split_scope_var(s0)
        return f'{prefix}{name}("{vname}","{scope}",{i0})'

    rendered = []
    ints = [i0, i1, i2]
    strs = [s0, s1]
    int_i = 0
    str_i = 0
    for spec in params:
        ptype = spec.split(":", 1)[0].upper()
        if ptype == "I":
            rendered.append(str(ints[int_i] if int_i < 3 else 0))
            int_i += 1
        elif ptype == "S":
            rendered.append(f'"{strs[str_i] if str_i < 2 else ""}"')
            str_i += 1
        elif ptype == "O":
            rendered.append(obj_str or "[ANYONE]")
    return f"{prefix}{name}({','.join(rendered)})"


def _format_action(fn_id, objs, i0, px, py, i1, i2, s0, s1, ids):
    if fn_id not in ids.act_by_id:
        return f'Action_{fn_id}({i0}, [{px}.{py}], "{s0}", "{s1}")'
    name, params = ids.act_by_id[fn_id]
    if name.lower() == "setglobal":
        vname, scope = _split_scope_var(s0)
        return f'{name}("{vname}","{scope}",{i0})'

    rendered = []
    ints = [i0, i1, i2]
    strs = [s0, s1]
    int_i = 0
    str_i = 0
    obj_val = objs[1] or objs[0] or objs[2] or "Myself"
    for spec in params:
        ptype = spec.split(":", 1)[0].upper()
        if ptype == "I":
            val = ints[int_i] if int_i < 3 else 0
            if "*Boolean" in spec:
                rendered.append("TRUE" if val else "FALSE")
            else:
                rendered.append(str(val))
            int_i += 1
        elif ptype == "S":
            rendered.append(f'"{strs[str_i] if str_i < 2 else ""}"')
            str_i += 1
        elif ptype == "P":
            rendered.append(f"[{px}.{py}]")
        elif ptype == "O":
            rendered.append(obj_val)
    return f"{name}({','.join(rendered)})"


def decompile_bcs_text(bcs_text, ids=None):
    """Decompile BCS text into readable BAF source."""
    if ids is None:
        ids = IDSRegistry()
    lines = [ln.rstrip("\r\n") for ln in bcs_text.splitlines()]
    i = 0
    n = len(lines)
    blocks = []

    while i < n:
        if lines[i].strip() == "CR":
            i += 1
            triggers = []
            responses = []
            if i < n and lines[i].strip() == "CO":
                i += 1
                while i < n and lines[i].strip() != "CO":
                    if lines[i].strip() == "TR":
                        i += 1
                        if i + 1 < n and lines[i].strip() != "TR":
                            tline = lines[i].strip()
                            oline = lines[i + 1].strip()
                            m = re.match(r'^(\d+)\s+(-?\d+)\s+(-?\d+)\s+(-?\d+)\s+(-?\d+)\s+"([^"]*)"\s+"([^"]*)"\s+OB$', tline)
                            if m:
                                fn_id = int(m.group(1)) & 0x3FFF
                                i0, flg, i1, i2 = int(m.group(2)), int(m.group(3)), int(m.group(4)), int(m.group(5))
                                s0, s1 = m.group(6), m.group(7)
                                obj_str = _decode_object(oline, ids)
                                triggers.append(_format_trigger(fn_id, i0, flg, i1, i2, s0, s1, obj_str, ids))
                            i += 2
                    i += 1
                i += 1
            if i < n and lines[i].strip() == "RS":
                i += 1
                while i < n and lines[i].strip() != "RS":
                    if lines[i].strip() == "RE":
                        i += 1
                        if i < n:
                            wm = re.match(r"^(\d+)(AC)?$", lines[i].strip())
                            weight = int(wm.group(1)) if wm else 100
                            has_ac = bool(wm and wm.group(2))
                            actions = []
                            if has_ac:
                                i += 1
                                while i < n and lines[i].strip() != "RE":
                                    if lines[i].strip() == "AC":
                                        i += 1
                                        continue
                                    am = re.match(r"^(\d+)OB$", lines[i].strip())
                                    if am and i + 6 < n:
                                        fn_id = int(am.group(1))
                                        obj0 = _decode_object(lines[i + 1], ids)
                                        obj1 = _decode_object(lines[i + 3], ids)
                                        obj2 = _decode_object(lines[i + 5], ids)
                                        aline = lines[i + 6].strip()
                                        pm = re.match(r'^(-?\d+)\s+(-?\d+)\s+(-?\d+)\s+(-?\d+)\s+(-?\d+)"([^"]*)"\s+"([^"]*)"\s+AC$', aline)
                                        if pm:
                                            i0, px, py, i1, i2 = (
                                                int(pm.group(1)),
                                                int(pm.group(2)),
                                                int(pm.group(3)),
                                                int(pm.group(4)),
                                                int(pm.group(5)),
                                            )
                                            s0, s1 = pm.group(6), pm.group(7)
                                            actions.append(_format_action(fn_id, (obj0, obj1, obj2), i0, px, py, i1, i2, s0, s1, ids))
                                        i += 7
                                    else:
                                        i += 1
                            responses.append((weight, actions))
                    i += 1
                i += 1
            blk = ["IF"]
            for t in (triggers or ["True()"]):
                blk.append(f"\t{t}")
            blk.append("THEN")
            for w, acts in responses:
                blk.append(f"\tRESPONSE #{w}")
                for a in acts:
                    blk.append(f"\t\t{a}")
            blk.append("END")
            blocks.append("\n".join(blk))
        i += 1
    return "\n\n".join(blocks) + "\n"


def list_scripts():
    """Return dict with bcs, baf, demo gui, and shared gui script lists."""
    from . import SHARED_GUISCRIPTS_DIR

    os.makedirs(SOURCE_DIR, exist_ok=True)
    bcs = sorted(f for f in os.listdir(OVERRIDE_DIR) if f.lower().endswith(".bcs"))
    baf = sorted(f for f in os.listdir(SOURCE_DIR) if f.lower().endswith(".baf"))
    gui = sorted(f for f in os.listdir(GUISCRIPTS_DIR) if f.lower().endswith(".py")) if os.path.isdir(GUISCRIPTS_DIR) else []
    shared_gui = []
    if os.path.isdir(SHARED_GUISCRIPTS_DIR):
        shared_gui = sorted(
            f for f in os.listdir(SHARED_GUISCRIPTS_DIR)
            if f.lower().endswith(".py") and os.path.isfile(os.path.join(SHARED_GUISCRIPTS_DIR, f))
        )
    return {"bcs": bcs, "baf": baf, "gui": gui, "shared_gui": shared_gui}


def _resolve_script(name):
    """Resolve script name to ('gui'|'baf'|'bcs', path, stem)."""
    if name.lower().endswith(".py") or os.path.exists(os.path.join(GUISCRIPTS_DIR, f"{name}.py")):
        fname = name if name.lower().endswith(".py") else f"{name}.py"
        return "gui", os.path.join(GUISCRIPTS_DIR, fname), os.path.splitext(fname)[0]
    stem = os.path.splitext(os.path.basename(name))[0]
    baf_path = os.path.join(SOURCE_DIR, f"{stem}.baf")
    bcs_path = resolve_override_file(f"{stem}.bcs") or os.path.join(OVERRIDE_DIR, f"{stem.lower()}.bcs")
    if name.lower().endswith(".baf") or os.path.exists(baf_path):
        return "baf", baf_path, stem
    if os.path.exists(bcs_path):
        return "bcs", bcs_path, stem
    return None, None, stem


def show_script(name):
    kind, path, _ = _resolve_script(name)
    if not kind or not os.path.exists(path):
        raise FileNotFoundError(f"Script not found: {name}")
    with open(path, "r", encoding="utf-8", errors="replace") as f:
        text = f.read()
    if kind == "bcs":
        return decompile_bcs_text(text)
    return text


def compile_script(name_or_path):
    """Compile a .baf file (by name or path) to game/override/<stem>.bcs and update chitin.key."""
    if os.path.exists(name_or_path):
        baf_path = os.path.abspath(name_or_path)
    else:
        stem = os.path.splitext(os.path.basename(name_or_path))[0]
        baf_path = os.path.join(SOURCE_DIR, f"{stem}.baf")
    if not os.path.exists(baf_path):
        raise FileNotFoundError(f"BAF source not found: {baf_path}")
    stem = os.path.splitext(os.path.basename(baf_path))[0].lower()
    if len(stem.encode("ascii")) > 8:
        raise ValueError(f"Script name '{stem}' exceeds 8-character Infinity Engine ResRef limit.")
    with open(baf_path, "r", encoding="utf-8") as f:
        bcs_text = compile_baf_text(f.read())
    bcs_path = os.path.join(OVERRIDE_DIR, f"{stem}.bcs")
    with open(bcs_path, "w", encoding="utf-8") as f:
        f.write(bcs_text)
    key_cnt, _ = rebuild_key()
    return baf_path, bcs_path, key_cnt


def decompile_script(name_or_path, out_path=None):
    """Decompile a .bcs file into game/override/source/<stem>.baf."""
    if os.path.exists(name_or_path):
        bcs_path = os.path.abspath(name_or_path)
    else:
        bcs_path = resolve_override_file(name_or_path, exts=["bcs"])
    if not bcs_path or not os.path.exists(bcs_path):
        raise FileNotFoundError(f"BCS file not found: {name_or_path}")
    stem = os.path.splitext(os.path.basename(bcs_path))[0].lower()
    os.makedirs(SOURCE_DIR, exist_ok=True)
    baf_path = out_path or os.path.join(SOURCE_DIR, f"{stem}.baf")
    with open(bcs_path, "r", encoding="utf-8", errors="replace") as f:
        baf_text = decompile_bcs_text(f.read())
    with open(baf_path, "w", encoding="utf-8") as f:
        f.write(baf_text)
    return bcs_path, baf_path


BAF_TEMPLATES = {
    "area": """// Area Script Template
IF
\tGlobal("{stem}_init","GLOBAL",0)
THEN
\tRESPONSE #100
\t\tSetGlobal("{stem}_init","GLOBAL",1)
\t\tWeather(0)
END
""",
    "npc": """// NPC / Actor Behavior Script Template
IF
\tSee(Player1)
\tGlobal("{stem}_seen","GLOBAL",0)
THEN
\tRESPONSE #100
\t\tSetGlobal("{stem}_seen","GLOBAL",1)
\t\tRandomTurn()
END
""",
    "cutscene": """// Cutscene Script Template
IF
\tTrue()
THEN
\tRESPONSE #100
\t\tCutSceneId(Player1)
\t\tWait(1)
\t\tMoveViewObject(Player1,4)
\t\tEndCutSceneMode()
END
""",
    "global-trigger": """// Global Flag Trigger Template
IF
\tGlobal("{stem}_flag","GLOBAL",1)
THEN
\tRESPONSE #100
\t\tSetGlobal("{stem}_flag","GLOBAL",2)
\t\tDayNight(0)
END
""",
}

GUI_TEMPLATE = '''"""Custom GUIScript window/module."""

import GemRB
from GUIDefines import *

CustomWindow = None


def OnLoad():
\tOpen{cls}Window()


def Close{cls}Window():
\tglobal CustomWindow
\tif CustomWindow:
\t\tCustomWindow.Close()
\t\tCustomWindow = None


def Open{cls}Window():
\tglobal CustomWindow
\tif CustomWindow:
\t\tClose{cls}Window()
\t\treturn
\tCustomWindow = GemRB.CreateView(70, 255, {{"x": 160, "y": 80, "w": 480, "h": 220}})
\tCustomWindow.SetFlags(WF_BORDERLESS | WF_ALPHA_CHANNEL, OP_OR)
\tCustomWindow.SetBackground({{"r": 16, "g": 22, "b": 32, "a": 240}})
\tLabel = CustomWindow.CreateLabel(1, 20, 20, 440, 28, "NORMAL", "[{stem}] Custom GUI Module", IE_FONT_ALIGN_LEFT | IE_FONT_SINGLE_LINE)
\tLabel.SetColor({{"r": 255, "g": 220, "b": 130, "a": 255}})
\tCloseBtn = CustomWindow.CreateButton(2, 160, 170, 160, 28)
\tCloseBtn.SetFlags(IE_GUI_BUTTON_NO_IMAGE | IE_GUI_BUTTON_NORMAL, OP_SET)
\tCloseBtn.SetBackground({{"r": 55, "g": 32, "b": 38, "a": 240}})
\tCloseBtn.SetColor({{"r": 255, "g": 220, "b": 220, "a": 255}}, 0)
\tCloseBtn.SetText("Close (ESC)")
\tCloseBtn.OnPress(Close{cls}Window)
\tCloseBtn.MakeEscape()
'''


def load_scripting_catalog():
    """Load the generated full GemRB/IE scripting catalog JSON (Actions, Triggers, Objects, Effects, GemRB API)."""
    import json
    cat_path = os.path.join(os.path.dirname(os.path.abspath(__file__)), "scripting_catalog.json")
    if os.path.exists(cat_path):
        with open(cat_path, "r", encoding="utf-8") as f:
            return json.load(f)
    return {"counts": {}, "actions": [], "triggers": [], "objects": [], "effects": [], "gemrb_api": []}


def new_script(name, script_type="baf", template="area", edit=False, editor=None):
    """Create a new BAF/BCS or GUIScript file from a template."""
    if script_type == "gui":
        stem = os.path.splitext(os.path.basename(name))[0]
        path = os.path.join(GUISCRIPTS_DIR, f"{stem}.py")
        content = GUI_TEMPLATE.format(stem=stem, cls=re.sub(r"[^A-Za-z0-9]", "", stem.title()) or "Custom")
        with open(path, "w", encoding="utf-8") as f:
            f.write(content)
        if edit:
            open_in_editor(path, editor=editor)
        return "gui", path, None

    stem = os.path.splitext(os.path.basename(name))[0].lower()
    if len(stem.encode("ascii")) > 8:
        raise ValueError(f"BAF/BCS ResRef '{stem}' must be <= 8 ASCII characters.")
    os.makedirs(SOURCE_DIR, exist_ok=True)
    baf_path = os.path.join(SOURCE_DIR, f"{stem}.baf")
    tpl = BAF_TEMPLATES.get(template, BAF_TEMPLATES["area"])
    with open(baf_path, "w", encoding="utf-8") as f:
        f.write(tpl.format(stem=stem))
    if edit:
        open_in_editor(baf_path, editor=editor)
    _, bcs_path, key_cnt = compile_script(baf_path)
    return "baf", baf_path, (bcs_path, key_cnt)


def edit_script(name, editor=None):
    """Edit a .py GUIScript or .baf/.bcs GameScript; auto-compiles .baf -> .bcs after save."""
    kind, path, stem = _resolve_script(name)
    if kind is None:
        raise FileNotFoundError(f"Script '{name}' not found. Use `script new` to create it.")
    if kind == "bcs":
        _, path = decompile_script(path)
        kind = "baf"
    open_in_editor(path, editor=editor)
    if kind == "baf":
        _, bcs_path, key_cnt = compile_script(path)
        return kind, path, bcs_path, key_cnt
    return kind, path, None, None


def validate_script(name_or_path):
    """Validate a .py GUIScript or .baf/.bcs GameScript."""
    if os.path.exists(name_or_path) and name_or_path.endswith(".py"):
        py_compile.compile(name_or_path, doraise=True)
        return f"OK (Python syntax valid): {name_or_path}"
    kind, path, _ = _resolve_script(name_or_path)
    if kind == "gui":
        py_compile.compile(path, doraise=True)
        return f"OK (Python syntax valid): {path}"
    if kind == "baf":
        with open(path, "r", encoding="utf-8") as f:
            compile_baf_text(f.read())
        return f"OK (BAF compiles cleanly): {path}"
    if kind == "bcs":
        with open(path, "r", encoding="utf-8") as f:
            baf = decompile_bcs_text(f.read())
        compile_baf_text(baf)
        return f"OK (BCS round-trips cleanly): {path}"
    raise FileNotFoundError(f"Script not found: {name_or_path}")


def list_ids(which="all", search=None):
    """List IDS entries from action.ids, trigger.ids, or object.ids."""
    ids = IDSRegistry()
    groups = []
    if which in ("all", "action"):
        groups.append(("ACTION.IDS", ids.act_by_id))
    if which in ("all", "trigger"):
        groups.append(("TRIGGER.IDS", ids.trg_by_id))
    if which in ("all", "object"):
        groups.append(("OBJECT.IDS", ids.obj_by_id))

    q = search.lower() if search else None
    out = []
    for title, mapping in groups:
        items = []
        for num, (name, params) in sorted(mapping.items()):
            sig = f"{name}({', '.join(params)})" if params else name
            if q and q not in sig.lower():
                continue
            items.append((num, sig))
        out.append((title, items))
    return out
