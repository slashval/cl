"""Unified CLI router & Interactive CLI Workbench for Chrome Tools & GemRB Modules."""

import argparse
import os
import shlex
import sys

from . import area_mgr, bcs_mgr, blueprint_mgr, dlg_mgr, gfx_mgr, key_mgr, project_mgr, tlk_mgr


def _cmd_palette(_args):
    proj, _ = project_mgr.load_project()
    palette = key_mgr.show_aurora_palette()
    print(f"=== {proj.get('title', 'Chrome Tools Module').upper()} // MODULE PALETTE ===")
    for cat, items in palette.items():
        print(f"\n[{cat}] ({len(items)})")
        if not items:
            print("  (none)")
        else:
            line = "  " + ", ".join(items)
            print(line)


# --- SCRIPT HANDLERS ---

def _cmd_script(args):
    sub = args.script_cmd
    if sub == "list":
        res = bcs_mgr.list_scripts()
        print("GameScripts (.bcs):", ", ".join(res["bcs"]) or "(none)")
        print("BAF Sources (.baf):", ", ".join(res["baf"]) or "(none)")
        print("GUIScripts  (.py) :", ", ".join(res["gui"]) or "(none)")
    elif sub == "show":
        print(bcs_mgr.show_script(args.name), end="")
    elif sub == "compile":
        baf_p, bcs_p, kcnt = bcs_mgr.compile_script(args.name)
        print(f"Compiled {baf_p} -> {bcs_p} (chitin.key: {kcnt} entries)")
    elif sub == "decompile":
        bcs_p, baf_p = bcs_mgr.decompile_script(args.name, out_path=args.out)
        print(f"Decompiled {bcs_p} -> {baf_p}")
    elif sub in ("new", "wizard"):
        kind, path, extra = bcs_mgr.new_script(
            args.name, script_type=args.type, template=args.template, edit=args.edit, editor=args.editor
        )
        if kind == "gui":
            print(f"Created GUIScript: {path}")
        else:
            bcs_p, kcnt = extra
            print(f"Created BAF: {path} -> compiled {bcs_p} (chitin.key: {kcnt} entries)")
    elif sub == "edit":
        kind, path, bcs_p, kcnt = bcs_mgr.edit_script(args.name, editor=args.editor)
        if kind == "baf":
            print(f"Edited {path} -> compiled {bcs_p} (chitin.key: {kcnt} entries)")
        else:
            print(f"Edited {path}")
    elif sub == "validate":
        print(bcs_mgr.validate_script(args.name))
    elif sub == "ids":
        for title, items in bcs_mgr.list_ids(which=args.which, search=args.search):
            print(f"=== {title} ({len(items)}) ===")
            for num, sig in items:
                print(f"  {num:4d} (0x{num:04x})  {sig}")


# --- DIALOG & TLK HANDLERS ---

def _cmd_dialog(args):
    sub = args.dialog_cmd
    if sub == "list":
        dlgs, ds = dlg_mgr.list_dialogs()
        print("Binary Dialogs (.dlg):")
        for d in dlgs:
            print(f"  {d['file']:16s}  states={d['states']:2d}  transitions={d['transitions']:2d}")
        print("Dialog Sources (.d):", ", ".join(ds) or "(none)")
    elif sub == "show":
        path = dlg_mgr.resolve_override_file(args.name, exts=["dlg"])
        if not path:
            raise FileNotFoundError(f"Dialog not found: {args.name}")
        stem = os.path.splitext(os.path.basename(path))[0]
        print(dlg_mgr.decompile_dlg_to_d_text(dlg_mgr.read_dlg(path), stem))
    elif sub == "tree":
        path = dlg_mgr.resolve_override_file(args.name, exts=["dlg"])
        if not path:
            raise FileNotFoundError(f"Dialog not found: {args.name}")
        stem = os.path.splitext(os.path.basename(path))[0]
        print(dlg_mgr.format_aurora_tree(dlg_mgr.read_dlg(path), stem))
    elif sub == "compile":
        d_p, dlg_p, sc, kcnt = dlg_mgr.compile_dialog(args.name)
        print(f"Compiled {d_p} -> {dlg_p} ({sc} states, chitin.key: {kcnt} entries)")
    elif sub == "decompile":
        dlg_p, d_p = dlg_mgr.decompile_dialog(args.name, out_path=args.out)
        print(f"Decompiled {dlg_p} -> {d_p}")
    elif sub == "new":
        d_p, dlg_p, sc, kcnt = dlg_mgr.new_dialog(
            args.name, template=args.template, edit=args.edit, editor=args.editor
        )
        print(f"Created {d_p} -> compiled {dlg_p} ({sc} states, chitin.key: {kcnt} entries)")
    elif sub == "edit":
        d_p, dlg_p, sc, kcnt = dlg_mgr.edit_dialog(args.name, editor=args.editor)
        print(f"Edited {d_p} -> compiled {dlg_p} ({sc} states, chitin.key: {kcnt} entries)")
    elif sub == "add-state":
        idx, ref = dlg_mgr.add_state_to_dialog(args.name, args.say, condition=args.condition)
        print(f"Added State #{idx} (StrRef #{ref}) to {args.name}.dlg")
    elif sub == "add-reply":
        idx, ref = dlg_mgr.add_reply_to_dialog(
            args.name,
            args.state,
            args.reply,
            condition=args.condition,
            action=args.action,
            goto_state=args.goto,
            is_exit=args.exit,
        )
        print(f"Added Reply (StrRef #{ref}) to State #{idx} in {args.name}.dlg")
    elif sub == "tlk":
        tsub = args.tlk_cmd
        if tsub == "list":
            total, matches = tlk_mgr.list_strings(search=args.search, start=args.start, limit=args.limit)
            print(f"dialog.tlk: {total} total strings (showing {len(matches)})")
            for idx, txt, snd in matches:
                clean = txt.replace("\r", "").replace("\n", "\\n")
                if len(clean) > 90:
                    clean = clean[:87] + "..."
                snd_tag = f" [snd={snd}]" if snd else ""
                print(f"  #{idx:<4d}{snd_tag}: {clean}")
        elif tsub == "get":
            txt = tlk_mgr.get_string(args.strref)
            if txt is None:
                raise IndexError(f"StrRef #{args.strref} not found.")
            print(f"#{args.strref}: {txt}")
        elif tsub == "set":
            tlk_mgr.set_string(args.strref, args.text, sound=args.sound)
            print(f"Updated StrRef #{args.strref}")
        elif tsub == "add":
            ref = tlk_mgr.add_string(args.text, sound=args.sound or "", reuse_existing=args.reuse)
            print(f"StrRef #{ref}: {args.text}")


# --- GRAPHICS & GIMP HANDLERS ---

def _cmd_gfx(args):
    sub = args.gfx_cmd
    if sub == "list":
        rows = gfx_mgr.list_graphics(kind=args.type)
        for fname, fmt, sz in rows:
            print(f"  {fname:24s}  {fmt:4s}  {sz:9d} bytes")
        print(f"Total: {len(rows)} graphic resources")
    elif sub == "info":
        info = gfx_mgr.inspect_graphic(args.asset)
        for k, v in info.items():
            print(f"  {k}: {v}")
    elif sub == "export":
        src, dest, meta = gfx_mgr.export_to_png(args.asset, out_path=args.out)
        print(f"Exported {src} -> {dest}")
        if meta:
            print(f"  metadata: {meta}")
    elif sub == "import":
        dest, kcnt = gfx_mgr.import_from_png(args.png, args.target, target_type=args.type)
        print(f"Imported {args.png} -> {dest} (chitin.key: {kcnt} entries)")
    elif sub == "sync":
        png_p, tis_p, mos_p, kcnt = gfx_mgr.sync_area_graphics(args.area)
        print(f"Synced {png_p} -> {tis_p} & {mos_p} (chitin.key: {kcnt} entries)")
    elif sub == "gimp":
        res = gfx_mgr.open_in_gimp(
            args.asset, no_wait=args.no_wait, no_sync=args.no_sync, batch=args.batch, dry_run=args.dry_run
        )
        print(f"Source   : {res['source']}")
        print(f"Edit file: {res['edit_file']}")
        print(f"Command  : {' '.join(res['cmd'])}")
        if res["synced"]:
            print(f"Synced   : {', '.join(res['synced'])}")
    elif sub == "new":
        dest, kcnt = gfx_mgr.create_template_graphic(
            args.name, kind=args.type, size=args.size, launch_gimp=args.gimp
        )
        print(f"Created placeholder graphic: {dest} (chitin.key: {kcnt} entries)")


# --- CREATURE, ITEM, TABLE, AREA, KEY HANDLERS ---

def _cmd_creature(args):
    sub = args.cre_cmd
    if sub == "list":
        for c in blueprint_mgr.list_creatures():
            print(f"  {c['file']:14s}  name={c['long_name']!r:18s}  hp={c['hp']}/{c['max_hp']}  dlg={c['dialog'] or '-':8s}  scr={c['script_override'] or '-'}")
    elif sub == "show":
        p = blueprint_mgr.resolve_override_file(args.name, exts=["cre"])
        if not p:
            raise FileNotFoundError(f"Creature not found: {args.name}")
        for k, v in blueprint_mgr.read_creature(p).items():
            print(f"  {k}: {v}")
    elif sub == "new":
        c = blueprint_mgr.new_creature(
            args.name, base=args.base, long_name=args.long_name, short_name=args.short_name, hp=args.hp, dlg=args.dlg, script=args.script, portrait=args.portrait
        )
        print(f"Created creature {c['file']}: name={c['long_name']!r}, hp={c['hp']}, dlg={c['dialog']}, script={c['script_override']}")
    elif sub == "set":
        c = blueprint_mgr.update_creature(
            args.name, long_name=args.long_name, short_name=args.short_name, hp=args.hp, dlg=args.dlg, script=args.script, portrait=args.portrait, script_name=args.script_name
        )
        print(f"Updated creature {c['file']}: name={c['long_name']!r}, hp={c['hp']}, dlg={c['dialog']}, script={c['script_override']}")


def _cmd_item(args):
    sub = args.itm_cmd
    if sub == "list":
        for it in blueprint_mgr.list_items():
            print(f"  {it['file']:14s}  name={it['name']!r:18s}  price={it['price']}  wt={it['weight']}  icon={it['icon']}")
    elif sub == "show":
        p = blueprint_mgr.resolve_override_file(args.name, exts=["itm"])
        if not p:
            raise FileNotFoundError(f"Item not found: {args.name}")
        for k, v in blueprint_mgr.read_item(p).items():
            print(f"  {k}: {v}")
    elif sub == "new":
        it = blueprint_mgr.new_item(
            args.name, base=args.base, item_name=args.item_name, desc=args.desc, price=args.price, weight=args.weight, icon=args.icon
        )
        print(f"Created item {it['file']}: name={it['name']!r}, price={it['price']}, weight={it['weight']}")
    elif sub == "set":
        it = blueprint_mgr.update_item(
            args.name, item_name=args.item_name, desc=args.desc, price=args.price, weight=args.weight, icon=args.icon
        )
        print(f"Updated item {it['file']}: name={it['name']!r}, price={it['price']}, weight={it['weight']}")


def _cmd_table(args):
    sub = args.table_cmd
    if sub == "list":
        for fn in blueprint_mgr.list_tables():
            print(f"  {fn}")
    elif sub == "show":
        path, text = blueprint_mgr.show_table(args.name)
        print(f"=== {path} ===")
        print(text, end="")
    elif sub == "get":
        print(blueprint_mgr.get_table_cell(args.name, args.row, args.col))
    elif sub == "set":
        path = blueprint_mgr.set_table_cell(args.name, args.row, args.col, args.value)
        print(f"Updated {path}: [{args.row}][{args.col}] = {args.value}")
    elif sub == "edit":
        path = blueprint_mgr.edit_table(args.name, editor=args.editor)
        print(f"Edited {path}")


def _cmd_area(args):
    sub = args.area_cmd
    if sub == "list":
        for fn in area_mgr.list_areas():
            print(f"  {fn}")
    elif sub == "show":
        info = area_mgr.read_area(args.name)
        print(f"=== AREA: {info['file']} (WED={info['wed']}, Script={info['script'] or '-'}, Doors={info['doors_count']}) ===")
        print(f"Actors ({len(info['actors'])}):")
        for a in info["actors"]:
            print(f"  [{a['index']}] {a['name']:16s} pos=({a['x']},{a['y']}) cre={a['cre']:8s} dlg={a['dialog'] or '-':8s} scr={a['script_override'] or '-'}")
        print(f"Regions / Triggers ({len(info['regions'])}):")
        for r in info["regions"]:
            print(f"  [{r['index']}] {r['name']:18s} type={r['type']:9s} center=({r['cx']},{r['cy']}) dest={r['dest'] or '-':8s} scr={r['script'] or '-'}")
        print(f"Entrances ({len(info['entrances'])}):")
        for e in info["entrances"]:
            print(f"  [{e['index']}] {e['name']:18s} pos=({e['x']},{e['y']}) face={e['face']}")
        print(f"Containers ({len(info['containers'])}):")
        for c in info["containers"]:
            print(f"  [{c['index']}] {c['name']:18s} pos=({c['x']},{c['y']})")
    elif sub == "map":
        print(area_mgr.render_ascii_map(args.name))
    elif sub == "set-script":
        info = area_mgr.set_area_script(args.name, args.script)
        print(f"Updated {info['file']} area script -> {info['script']}")
    elif sub == "set-actor":
        info = area_mgr.set_actor(
            args.name, args.actor, pos=args.pos, dlg=args.dlg, script=args.script, cre=args.cre, new_name=args.new_name
        )
        print(f"Updated actor '{args.actor}' in {info['file']}")
    elif sub == "add-actor":
        info = area_mgr.add_actor(
            args.name, args.actor_name, args.cre, args.x, args.y, dlg=args.dlg, script=args.script
        )
        print(f"Added actor '{args.actor_name}' ({args.cre}) at ({args.x},{args.y}) to {info['file']} (total actors={len(info['actors'])})")
    elif sub == "new":
        created = project_mgr.generate_blank_area(
            args.name, cols=args.cols, rows=args.rows, title=args.title or args.name.upper(), area_script=args.script or "", theme=args.theme
        )
        print(f"Created area {created['are']} ({created['world_w']}x{created['world_h']})")


def _cmd_project(args):
    sub = args.project_cmd
    if sub == "list":
        for p in project_mgr.list_projects():
            mark = "*" if p["active"] else " "
            print(f" {mark} {p['id']:16s}  {p['title']} ({p['path']})")
    elif sub == "activate":
        res = project_mgr.activate_project(args.path)
        print(f"Activated {res['project'].get('title')} ({res['key_count']} resources in chitin.key)")
    elif sub == "create":
        res = project_mgr.create_project(
            args.id,
            title=args.title or args.id.title(),
            author=args.author or "Game Developer",
            start_area=args.area or "AR0001",
            cols=args.cols,
            rows=args.rows,
        )
        print(f"Created and activated project '{args.id}' at {res['path']}")
    elif sub == "validate":
        rep = project_mgr.validate_module()
        print(f"Validation: ok={rep['ok']} errors={rep['errors']} warnings={rep['warnings']}")
        for iss in rep["issues"]:
            print(f"  [{iss['severity']}] {iss['resource']}: {iss['message']}")
    elif sub == "search":
        res = project_mgr.search_module(args.query)
        for m in res["matches"]:
            print(f"  [{m['category']}] {m['file']} ({m['location']}): {m['snippet']}")
        print(f"Total matches: {len(res['matches'])}")
    elif sub == "compile-all":
        res = project_mgr.compile_all_module()
        print(f"Compiled BAF={len(res['compiled_baf'])} DLG={len(res['compiled_dlg'])} key={res['key_count']} errors={len(res['errors'])}")


def _cmd_spell(args):
    if args.spl_cmd == "list":
        for s in blueprint_mgr.list_spells():
            print(f"  {s['file']:14s}  lvl={s['level']}  icon={s['icon']:8s}  {s['name']}")
    elif args.spl_cmd == "new":
        s = blueprint_mgr.new_spell(args.name, spell_name=args.spell_name or args.name.title(), level=args.level)
        print(f"Created spell {s['file']}: {s['name']}")


def _cmd_store(args):
    if args.sto_cmd == "list":
        for s in blueprint_mgr.list_stores():
            print(f"  {s['file']:14s}  items={len(s['items']):2d}  {s['name']}")
    elif args.sto_cmd == "new":
        s = blueprint_mgr.new_store(args.name, store_name=args.store_name or args.name.title())
        print(f"Created store {s['file']}: {s['name']}")


def _cmd_key(args):
    sub = args.key_cmd
    if sub == "rebuild":
        cnt, skipped = key_mgr.rebuild_key()
        print(f"Rebuilt chitin.key: {cnt} resources indexed ({len(skipped)} skipped)")
    elif sub == "list":
        rows = key_mgr.list_key_resources(ext_filter=args.ext)
        for r in rows:
            status = "OK" if r["exists"] else "MISSING"
            print(f"  {r['resref']:8s}  .{r['ext']:4s}  (0x{r['type_id']:03x})  [{status}]")
        print(f"Total: {len(rows)} entries")


def _cmd_shell(_args):
    print("Chrome Tools — Modular Infinity Engine CLI Workbench")
    print("Type any subcommand (e.g., 'project list', 'palette', 'script list', 'area list'), or 'help' / 'exit'.")
    parser = build_parser()
    while True:
        try:
            raw = input("cl> ").strip()
        except (EOFError, KeyboardInterrupt):
            print()
            break
        if not raw:
            continue
        if raw in ("exit", "quit", "q"):
            break
        if raw in ("help", "?"):
            parser.print_help()
            continue
        try:
            argv = shlex.split(raw)
            parsed = parser.parse_args(argv)
            if hasattr(parsed, "func"):
                parsed.func(parsed)
        except SystemExit:
            pass
        except Exception as exc:
            print(f"Error: {exc}", file=sys.stderr)


def build_parser():
    p = argparse.ArgumentParser(
        prog="cl-tool",
        description="Chrome Tools — Modular Infinity Engine & GemRB CLI Toolset",
    )
    sub = p.add_subparsers(dest="command", required=True)

    # palette / module
    p_pal = sub.add_parser("palette", aliases=["module"], help="Module Explorer & Blueprint Palette")
    p_pal.set_defaults(func=_cmd_palette)

    # shell
    p_sh = sub.add_parser("shell", help="Interactive CLI Workbench")
    p_sh.set_defaults(func=_cmd_shell)

    # script
    p_scr = sub.add_parser("script", help="Edit/compile/decompile GameScripts (.baf/.bcs) & GUIScripts (.py)")
    ssub = p_scr.add_subparsers(dest="script_cmd", required=True)
    ssub.add_parser("list", help="List all .bcs, .baf, and GUIScripts").set_defaults(func=_cmd_script)

    ps_show = ssub.add_parser("show", help="Print .py, .baf, or decompiled .bcs")
    ps_show.add_argument("name")
    ps_show.set_defaults(func=_cmd_script)

    ps_comp = ssub.add_parser("compile", help="Compile .baf -> .bcs and update chitin.key")
    ps_comp.add_argument("name")
    ps_comp.set_defaults(func=_cmd_script)

    ps_dec = ssub.add_parser("decompile", help="Decompile .bcs -> source/<name>.baf")
    ps_dec.add_argument("name")
    ps_dec.add_argument("-o", "--out")
    ps_dec.set_defaults(func=_cmd_script)

    for cmd_name in ("new", "wizard"):
        ps_new = ssub.add_parser(cmd_name, help="Create a new script from a template")
        ps_new.add_argument("name")
        ps_new.add_argument("--type", choices=["baf", "gui"], default="baf")
        ps_new.add_argument("--template", choices=["area", "npc", "cutscene", "global-trigger"], default="area")
        ps_new.add_argument("--edit", action="store_true")
        ps_new.add_argument("--editor")
        ps_new.set_defaults(func=_cmd_script)

    ps_ed = ssub.add_parser("edit", help="Open script in editor (auto-decompiling/recompiling .bcs)")
    ps_ed.add_argument("name")
    ps_ed.add_argument("--editor")
    ps_ed.set_defaults(func=_cmd_script)

    ps_val = ssub.add_parser("validate", help="Validate .py or .baf/.bcs syntax")
    ps_val.add_argument("name")
    ps_val.set_defaults(func=_cmd_script)

    ps_ids = ssub.add_parser("ids", help="Browse action.ids / trigger.ids / object.ids")
    ps_ids.add_argument("--which", choices=["all", "action", "trigger", "object"], default="all")
    ps_ids.add_argument("--search")
    ps_ids.set_defaults(func=_cmd_script)

    # dialog
    p_dlg = sub.add_parser("dialog", help="Conversation Editor (.d <-> .dlg) & dialog.tlk")
    dsub = p_dlg.add_subparsers(dest="dialog_cmd", required=True)
    dsub.add_parser("list", help="List .dlg and .d conversation files").set_defaults(func=_cmd_dialog)

    for cname in ("show", "tree"):
        pd_x = dsub.add_parser(cname, help=f"Display {'conversation tree' if cname == 'tree' else '.D source'} for dialog")
        pd_x.add_argument("name")
        pd_x.set_defaults(func=_cmd_dialog)

    pd_c = dsub.add_parser("compile", help="Compile .d -> .dlg (auto-adds inline strings to dialog.tlk)")
    pd_c.add_argument("name")
    pd_c.set_defaults(func=_cmd_dialog)

    pd_d = dsub.add_parser("decompile", help="Decompile .dlg -> source/<name>.d")
    pd_d.add_argument("name")
    pd_d.add_argument("-o", "--out")
    pd_d.set_defaults(func=_cmd_dialog)

    pd_n = dsub.add_parser("new", help="Create a new conversation from a template")
    pd_n.add_argument("name")
    pd_n.add_argument("--template", choices=["npc", "merchant", "quest", "branching"], default="npc")
    pd_n.add_argument("--edit", action="store_true")
    pd_n.add_argument("--editor")
    pd_n.set_defaults(func=_cmd_dialog)

    pd_e = dsub.add_parser("edit", help="Edit conversation in editor and recompile .dlg")
    pd_e.add_argument("name")
    pd_e.add_argument("--editor")
    pd_e.set_defaults(func=_cmd_dialog)

    pd_as = dsub.add_parser("add-state", help="Append an NPC state node to a .dlg")
    pd_as.add_argument("name")
    pd_as.add_argument("--say", required=True)
    pd_as.add_argument("--condition", default="")
    pd_as.set_defaults(func=_cmd_dialog)

    pd_ar = dsub.add_parser("add-reply", help="Append a PC reply node to a state in .dlg")
    pd_ar.add_argument("name")
    pd_ar.add_argument("--state", type=int, required=True)
    pd_ar.add_argument("--reply", required=True)
    pd_ar.add_argument("--condition", default="")
    pd_ar.add_argument("--action", default="")
    pd_ar.add_argument("--goto", type=int)
    pd_ar.add_argument("--exit", action="store_true")
    pd_ar.set_defaults(func=_cmd_dialog)

    pd_tlk = dsub.add_parser("tlk", help="Inspect and edit game/dialog.tlk strings")
    tsub = pd_tlk.add_subparsers(dest="tlk_cmd", required=True)
    pt_l = tsub.add_parser("list", help="List or search strings")
    pt_l.add_argument("--search")
    pt_l.add_argument("--start", type=int, default=0)
    pt_l.add_argument("--limit", type=int, default=40)
    pt_l.set_defaults(func=_cmd_dialog)

    pt_g = tsub.add_parser("get", help="Get string by StrRef")
    pt_g.add_argument("strref", type=int)
    pt_g.set_defaults(func=_cmd_dialog)

    pt_s = tsub.add_parser("set", help="Set string by StrRef")
    pt_s.add_argument("strref", type=int)
    pt_s.add_argument("text")
    pt_s.add_argument("--sound")
    pt_s.set_defaults(func=_cmd_dialog)

    pt_a = tsub.add_parser("add", help="Add new string to dialog.tlk")
    pt_a.add_argument("text")
    pt_a.add_argument("--sound")
    pt_a.add_argument("--reuse", action="store_true")
    pt_a.set_defaults(func=_cmd_dialog)

    # gfx
    p_gfx = sub.add_parser("gfx", help="Texture/Tileset/Sprite Manager & GIMP editor pipeline")
    gsub = p_gfx.add_subparsers(dest="gfx_cmd", required=True)
    pg_l = gsub.add_parser("list", help="List textures, tilesets, mosaics, and sprites")
    pg_l.add_argument("--type", choices=["png", "bmp", "tis", "mos", "bam"])
    pg_l.set_defaults(func=_cmd_gfx)

    pg_i = gsub.add_parser("info", help="Inspect graphic asset metadata")
    pg_i.add_argument("asset")
    pg_i.set_defaults(func=_cmd_gfx)

    pg_ex = gsub.add_parser("export", help="Export .tis/.mos/.bam/.bmp to editable PNG")
    pg_ex.add_argument("asset")
    pg_ex.add_argument("-o", "--out")
    pg_ex.set_defaults(func=_cmd_gfx)

    pg_im = gsub.add_parser("import", help="Import/compile PNG back into .tis/.mos/.bam/.png/.bmp")
    pg_im.add_argument("png")
    pg_im.add_argument("--target", required=True)
    pg_im.add_argument("--type", choices=["tis", "mos", "bam", "png", "bmp"])
    pg_im.set_defaults(func=_cmd_gfx)

    pg_sy = gsub.add_parser("sync", help="Sync <area>.png -> <area>.tis & <area>.mos minimap")
    pg_sy.add_argument("area")
    pg_sy.set_defaults(func=_cmd_gfx)

    pg_gi = gsub.add_parser("gimp", help="Open asset in GIMP (auto-exporting & re-syncing on save)")
    pg_gi.add_argument("asset")
    pg_gi.add_argument("--no-wait", action="store_true")
    pg_gi.add_argument("--no-sync", action="store_true")
    pg_gi.add_argument("--batch")
    pg_gi.add_argument("--dry-run", action="store_true")
    pg_gi.set_defaults(func=_cmd_gfx)

    pg_nw = gsub.add_parser("new", help="Create a new placeholder dev graphic")
    pg_nw.add_argument("name")
    pg_nw.add_argument("--type", choices=["portrait", "ui", "dialog_view", "title", "tileset", "sprite"], default="ui")
    pg_nw.add_argument("--size")
    pg_nw.add_argument("--gimp", action="store_true")
    pg_nw.set_defaults(func=_cmd_gfx)

    # creature
    p_cre = sub.add_parser("creature", help="Creature Blueprint (.cre) Editor")
    csub = p_cre.add_subparsers(dest="cre_cmd", required=True)
    csub.add_parser("list", help="List creature blueprints").set_defaults(func=_cmd_creature)
    pc_s = csub.add_parser("show", help="Show creature blueprint properties")
    pc_s.add_argument("name")
    pc_s.set_defaults(func=_cmd_creature)
    for cname in ("new", "set"):
        pc_x = csub.add_parser(cname, help=f"{'Create' if cname == 'new' else 'Edit'} creature blueprint")
        pc_x.add_argument("name")
        if cname == "new":
            pc_x.add_argument("--base", default="protagon")
        pc_x.add_argument("--long-name")
        pc_x.add_argument("--short-name")
        pc_x.add_argument("--hp", type=int)
        pc_x.add_argument("--dlg")
        pc_x.add_argument("--script")
        pc_x.add_argument("--portrait")
        if cname == "set":
            pc_x.add_argument("--script-name")
        pc_x.set_defaults(func=_cmd_creature)

    # item
    p_itm = sub.add_parser("item", help="Item Blueprint (.itm) Editor")
    isub = p_itm.add_subparsers(dest="itm_cmd", required=True)
    isub.add_parser("list", help="List item blueprints").set_defaults(func=_cmd_item)
    pi_s = isub.add_parser("show", help="Show item blueprint properties")
    pi_s.add_argument("name")
    pi_s.set_defaults(func=_cmd_item)
    for cname in ("new", "set"):
        pi_x = isub.add_parser(cname, help=f"{'Create' if cname == 'new' else 'Edit'} item blueprint")
        pi_x.add_argument("name")
        if cname == "new":
            pi_x.add_argument("--base", default="ruby")
        pi_x.add_argument("--item-name")
        pi_x.add_argument("--desc")
        pi_x.add_argument("--price", type=int)
        pi_x.add_argument("--weight", type=int)
        pi_x.add_argument("--icon")
        pi_x.set_defaults(func=_cmd_item)

    # table
    p_tbl = sub.add_parser("table", help="2DA Rules Table Viewer & Editor")
    tbsub = p_tbl.add_subparsers(dest="table_cmd", required=True)
    tbsub.add_parser("list", help="List .2da tables").set_defaults(func=_cmd_table)
    ptb_s = tbsub.add_parser("show", help="Print .2da table")
    ptb_s.add_argument("name")
    ptb_s.set_defaults(func=_cmd_table)
    ptb_g = tbsub.add_parser("get", help="Get cell value")
    ptb_g.add_argument("name")
    ptb_g.add_argument("row")
    ptb_g.add_argument("col")
    ptb_g.set_defaults(func=_cmd_table)
    ptb_st = tbsub.add_parser("set", help="Set cell value")
    ptb_st.add_argument("name")
    ptb_st.add_argument("row")
    ptb_st.add_argument("col")
    ptb_st.add_argument("value")
    ptb_st.set_defaults(func=_cmd_table)
    ptb_ed = tbsub.add_parser("edit", help="Edit .2da in text editor")
    ptb_ed.add_argument("name")
    ptb_ed.add_argument("--editor")
    ptb_ed.set_defaults(func=_cmd_table)

    # area
    p_are = sub.add_parser("area", help="Area (.are) Inspector, Actor Placer & Walkmesh Map")
    asub = p_are.add_subparsers(dest="area_cmd", required=True)
    asub.add_parser("list", help="List .are area files").set_defaults(func=_cmd_area)
    for cname in ("show", "map"):
        pa_x = asub.add_parser(cname, help=f"{'Inspect' if cname == 'show' else 'ASCII walkmesh map for'} area")
        pa_x.add_argument("name")
        pa_x.set_defaults(func=_cmd_area)
    pa_ss = asub.add_parser("set-script", help="Set area's master .bcs script")
    pa_ss.add_argument("name")
    pa_ss.add_argument("script")
    pa_ss.set_defaults(func=_cmd_area)
    pa_sa = asub.add_parser("set-actor", help="Modify an actor placed in an area")
    pa_sa.add_argument("name")
    pa_sa.add_argument("actor")
    pa_sa.add_argument("--pos", help="X,Y")
    pa_sa.add_argument("--dlg")
    pa_sa.add_argument("--script")
    pa_sa.add_argument("--cre")
    pa_sa.add_argument("--new-name")
    pa_sa.set_defaults(func=_cmd_area)
    pa_aa = asub.add_parser("add-actor", help="Place a new actor into an area")
    pa_aa.add_argument("name")
    pa_aa.add_argument("actor_name")
    pa_aa.add_argument("cre")
    pa_aa.add_argument("x", type=int)
    pa_aa.add_argument("y", type=int)
    pa_aa.add_argument("--dlg", default="")
    pa_aa.add_argument("--script", default="")
    pa_aa.set_defaults(func=_cmd_area)
    pa_nw = asub.add_parser("new", help="Generate a new blank area (.are/.wed/.tis/.mos/SR/LM/HT)")
    pa_nw.add_argument("name")
    pa_nw.add_argument("--title")
    pa_nw.add_argument("--cols", type=int, default=20)
    pa_nw.add_argument("--rows", type=int, default=15)
    pa_nw.add_argument("--script", default="")
    pa_nw.add_argument("--theme", default="grid")
    pa_nw.set_defaults(func=_cmd_area)

    # project
    p_pr = sub.add_parser("project", help="Project (.clproj) Switcher, Validator & Search")
    prsub = p_pr.add_subparsers(dest="project_cmd", required=True)
    prsub.add_parser("list", help="List available .clproj projects").set_defaults(func=_cmd_project)
    prsub.add_parser("validate", help="Run cross-reference validator on active project").set_defaults(func=_cmd_project)
    prsub.add_parser("compile-all", help="Batch compile BAF/D and rebuild chitin.key").set_defaults(func=_cmd_project)
    pr_act = prsub.add_parser("activate", help="Activate a .clproj file")
    pr_act.add_argument("path")
    pr_act.set_defaults(func=_cmd_project)
    pr_cr = prsub.add_parser("create", help="Create a new modular project")
    pr_cr.add_argument("id")
    pr_cr.add_argument("--title")
    pr_cr.add_argument("--author")
    pr_cr.add_argument("--area", default="AR0001")
    pr_cr.add_argument("--cols", type=int, default=20)
    pr_cr.add_argument("--rows", type=int, default=15)
    pr_cr.set_defaults(func=_cmd_project)
    pr_se = prsub.add_parser("search", help="Global search across module scripts/dialogs/areas/TLK")
    pr_se.add_argument("query")
    pr_se.set_defaults(func=_cmd_project)

    # spell & store
    p_sp = sub.add_parser("spell", help="Spell (.spl) Blueprint Editor")
    spsub = p_sp.add_subparsers(dest="spl_cmd", required=True)
    spsub.add_parser("list", help="List .spl blueprints").set_defaults(func=_cmd_spell)
    ps_n = spsub.add_parser("new", help="Create .spl spell")
    ps_n.add_argument("name")
    ps_n.add_argument("--spell-name")
    ps_n.add_argument("--level", type=int, default=1)
    ps_n.set_defaults(func=_cmd_spell)

    p_st = sub.add_parser("store", help="Store (.sto) Merchant Editor")
    stsub = p_st.add_subparsers(dest="sto_cmd", required=True)
    stsub.add_parser("list", help="List .sto stores").set_defaults(func=_cmd_store)
    pst_n = stsub.add_parser("new", help="Create .sto store")
    pst_n.add_argument("name")
    pst_n.add_argument("--store-name")
    pst_n.set_defaults(func=_cmd_store)

    # key
    p_key = sub.add_parser("key", help="chitin.key Resource Index Manager")
    ksub = p_key.add_subparsers(dest="key_cmd", required=True)
    ksub.add_parser("rebuild", help="Rebuild game/chitin.key from game/override/").set_defaults(func=_cmd_key)
    pk_l = ksub.add_parser("list", help="List resources indexed in chitin.key")
    pk_l.add_argument("--ext")
    pk_l.set_defaults(func=_cmd_key)

    return p


def main(argv=None):
    parser = build_parser()
    args = parser.parse_args(argv)
    try:
        args.func(args)
    except Exception as exc:
        print(f"Error: {exc}", file=sys.stderr)
        sys.exit(1)
