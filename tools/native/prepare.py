"""Prepare the game's C for the native build (docs/native/design.md, "Build:
the rewriter"): every delinked C source is preprocessed with clang for the
DS, rewritten so every pointer is a 4-byte reference (the DS address), and
written to build/native/gen/rewritten/<source path>; the data area and
function-reference numbers go to build/native/gen/khdays_data_area.h.

    extern/native-venv/bin/python tools/native/prepare.py [-j N] [--module M]
        [--check]

--check then compiles every rewritten file for arm64 (syntax only) and
reports errors by kind, as census.py does for the unrewritten sources.
Inputs are read from config/usa/arm9 at run time (delinks.txt is the file
list; symbols.txt places the game's data and functions).
"""
import argparse
import fcntl
import hashlib
import os
import re
import subprocess
import sys
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from modules import ROOT, load_modules  # noqa: E402

GEN = ROOT / "build" / "native" / "gen"
ABS = re.compile(r"\babs_[0-9a-f]{8}\b")
HOST_CFLAGS = [
    "-target", "arm64-apple-macos", "-std=gnu11", "-fsigned-char",
    # mwcc's layout: members aligned to at most 4 (khdays-port: MSVC /Zp4)
    # mwcc lays bit-fields out as MSVC does: each takes a whole unit of its
    # type (a u16 after "u32 a:1" sits 4 bytes on, not 2); checked against
    # mwccarm 2.0/sp1p5 on 16 cases, see docs/native/design.md
    "-fpack-struct=4", "-mms-bitfields", "-DKHDAYS_GAME_SIDE",
    "-w", "-ferror-limit=20",
    "-Wno-error=int-conversion", "-Wno-error=incompatible-function-pointer-types",
    "-Wno-error=return-mismatch", "-Wno-error=implicit-function-declaration",
    "-I" + str(ROOT / "port" / "compat"), "-I" + str(GEN),
]


# Native presentation and gameplay wrap these entry points through the same symbols
# that the rewriter uses for direct calls and the DS function table.
NATIVE_ROUTES = {
    "main": {
        "Battle_ApplyDirectionTouchInput",
        "Battle_ApplyTouchConfirmCancel",
        "Battle_CompareUnitOrderRecords",
        "Battle_DimInvalidAbilityTargetActors",
        "Battle_GetAbilityTargetResultClass",
        "Battle_RunAbilityTargetConfirmation",
        "Battle_RunAbilityTargetTileSelection",
        "Battle_RunUnitDirectionSelection",
        "Battle_RunUnitMovementSelection",
        "Battle_SetUnitSelectionEnabled",
        "Battle_TestAbilityTargetArea",
        "BattleMenu_BuildRootChoiceEntries",
        "FileEntry_Alloc",
        "FileEntry_Enqueue",
        "FileEntry_OpenPacked",
        "ItemMenu_CanSellItem",
        "ItemMenu_HandleItemListEvent",
        "ItemMenu_SetQuantity",
        "MenuWidget_DecodeEntryResultValues",
        "MenuWidget_GetEntryInitialDayCountdown",
        "MenuWidget_StartEntryCountdown",
        "Obj_BuildWindowTextPage",
        "Obj_StepWindowTextAndChoiceState",
        "Pad_GetPressed",
        "SaveData_ResetBlocksAndInitializeCounters",
        "SaveMenu_EncodeMainPayload",
        "SaveMenu_LoadSlotTwoLinkedPayloads",
        "SaveMenu_WriteDirectoryBlock",
        "SaveMenu_WriteEncodedMainPayload",
        "Scene_RequestChange",
        "ScriptBuiltin_RecordUnitTurnStart",
        "ScriptBuiltin_ScrollUnitStripFromPadMasks",
        "SpriteAnim_Update",
        "Unit_EvaluateEquipmentLearningProgress",
        "Unit_ChangeType",
        "Unit_CheckEquipmentForTemplateAndType",
        "Map_DrawTask",
        "Map_DrawScreenLayersTask",
        "Map_IntersectsViewportRectangle",
        "MapCursor_DrawGlobal",
        "Battle_DrawTask",
        "Graphics_DrawFadeOverlay",
        "Graphics_DrawFullscreenOverlay",
        "Scene3D_DrawBackdropGradient",
        "Scene_DrawUiTask",
        "UiObj_RenderOrthographicRootTreesTask",
        "SystemData_PollLoads",
        "UiWindow_BuildBattleStartBannerSequence",
        "UnitActor_DrawStatusIcons",
        "WorldMap_ResetMenuResumeStates",
    },
    "ov000": {
        "Graphics_AppendCommandRecord",
        "Graphics_AppendTypedCommandRecord",
    },
    "ov003": {
        "WorldMap_RollAuctionRewards",
    },
    "ov007": {
        "ClanPub_CalculateLeadSlotEvaluationValue",
        "ClanPub_CalculateMemberSlotEvaluationValue",
        "ClanPub_HandleUnitScrollInput",
    },
    "ov009": {"SaveMenu_LoadSlot"},
    "ov011": {
        "PartyMenu_ApplyBuiltEquipmentSet",
        "PartyMenu_FreeContext",
        "PartyMenu_HandleBankedListMessage",
        "PartyMenu_ImportUnitListState",
        "PartyMenu_SelectRankedEquipmentCandidate",
        "PartyMenu_UpdateChoiceAvailability",
    },
}


def program(module=None):
    """The game's objects and functions at their DS addresses."""
    from references.build import Program

    absolute, functions = {}, {}
    mods = load_modules()
    # abs_XXXXXXXX: an absolute linker symbol whose address is its value
    # (tools/configure.py write_lcf_symbols); the C takes its address
    for m in mods:
        for src in m.sources:
            if src.endswith(".c"):
                for n in ABS.findall((ROOT / src).read_text(errors="replace")):
                    absolute[n] = int(n[4:], 16)
    main = mods[0]
    absolute["ARM9_CTOR_START"] = main.sections[".ctor"][0]
    for m in mods:
        for s in m.symbols:
            if s.kind in ("data", "bss"):
                absolute[s.name] = s.addr
            elif s.kind in ("function", "label"):
                functions[s.name] = s.addr | (1 if s.attrs.startswith("thumb") else 0)
    repairs, tails = abi_repairs()
    from hal_functions import hal_functions, hal_word_results
    # every function the DS has is the game's, the HAL's C included: its
    # pointer parameters are references (emit.py host_symbol)
    game = {s.name for m in mods for s in m.symbols if s.kind in ("function", "label")}
    global_data, static_data, object_sizes = placed_data(mods, absolute)
    absolute.update(global_data)
    return Program(absolute=absolute, functions=functions, statics=static_data, repairs=repairs, tails=tails,
                   object_sizes=object_sizes,
                   routes=(NATIVE_ROUTES.get(module, set()) if module else set.union(*NATIVE_ROUTES.values())),
                   game_functions=game, extra_params={n: c for n, c in hal_functions().items() if n in game},
                   extra_word_results=hal_word_results() & game)


def stale_repairs():
    """Rows of abi_repairs.tsv naming a call site the census no longer has
    (a source fixed or renamed) or a tail function no C defines."""
    repairs, tails = abi_repairs()
    sites = set()
    for line in (GEN / "references_abi_sites.txt").read_text().splitlines():
        f = line.split("\t")
        sites.add((f[0], f[1], int(f[2])))
    defined = set((GEN / "references_defined_functions.txt").read_text().split())
    # abi_manual.tsv rows for sites the census cannot see (a caller passing
    # every declared parameter of a callee that forwards a register past
    # them) are reviewed by hand, not stale
    for line in (HERE / "abi_manual.tsv").read_text().splitlines():
        f = line.split("\t")
        if len(f) > 3 and not line.startswith("#") and f[2].isdigit():
            sites.add((f[0], f[1], int(f[2])))
    out = ["site %s %s %d" % k for k in repairs if not str(k[0]).startswith("#") and k not in sites]
    out += ["tail %s" % f for f in tails if f not in defined]
    return out


def abi_repairs():
    """tools/native/abi_repairs.tsv as the rewrite's index takes it."""
    repairs, tails = {}, {}
    path = HERE / "abi_repairs.tsv"
    if not path.exists():
        return repairs, tails
    for line in path.read_text().splitlines():
        if not line or line.startswith("#"):
            continue
        f = line.split("\t")
        if f[0] == "tail":
            tails[f[1]] = f[2]
        elif f[0] == "site":
            site = (f[1], f[2], int(f[3]))
            action, _, need = f[4].partition(":")
            if action == "deref":  # deref:I+OFF
                i, _, off = need.partition("+")
                repairs[site] = "deref"
                repairs[("#need",) + site] = [int(i)]
                repairs[("#deref",) + site] = (int(i), int(off or "0", 0))
                continue
            if action == "regs":  # regs:entry=K,const=V,prev,global=SYM+OFF,deref=K+OFF
                items = need.split(",")
                repairs[site] = "regs"
                repairs[("#regs",) + site] = items
                repairs[("#need",) + site] = sorted({int(it.split("=")[1].split("+")[0]) for it in items
                                                     if it.startswith(("entry=", "deref="))})
                continue
            if action in ("global", "const"):
                repairs[site] = f[4]  # global:NAME, whole
                continue
            repairs[site] = action
            if need:
                repairs[("#need",) + site] = [int(i) for i in need.split(",")]
    return repairs, tails


def _main_checkout():
    r = subprocess.run(["git", "-C", str(ROOT), "rev-parse", "--git-common-dir"], capture_output=True, text=True)
    return (ROOT / r.stdout.strip()).resolve().parent if r.returncode == 0 else ROOT


# the matching build's objects: this tree's (build/ is the main checkout's in
# a worktree), then the landing tree's, which every landing rebuilds
OBJECT_DIRS = [ROOT / "build" / "usa", _main_checkout().parent / "ffta2-decomp-worktrees.noindex" / "landing" / "build" / "usa"]
DATA_OBJECT = re.compile(r"^([0-9a-f]{8}) ([lg])\s+O (\.data|\.bss|\.rodata)\s+([0-9a-f]+) (\S+)$")


def placed_data(mods, configured):
    """Use registered section starts plus matching object symbol offsets.

    The local keys follow the emitter's names for file and function statics.
    Global owners omitted from symbols.txt can share storage with configured
    linker aliases and must use the same window addresses.
    """
    from references.build import file_key

    globals_found, statics, object_sizes, missing = {}, {}, {}, []
    for m in mods:
        for src, spans in m.source_sections.items():
            if not src.endswith(".c") or not {".data", ".bss", ".rodata"}.intersection(spans):
                continue
            candidates = ((directory / src).with_suffix(".o") for directory in OBJECT_DIRS)
            obj = next((candidate for candidate in candidates if candidate.is_file()), None)
            if obj is None:
                missing.append(src)
                continue
            dump = subprocess.run(["arm-none-eabi-objdump", "-t", str(obj)], capture_output=True,
                                  text=True, check=True)
            key = file_key(src)
            local = []
            for line in dump.stdout.splitlines():
                match = DATA_OBJECT.match(line.strip())
                if not match:
                    continue
                offset, scope, section, size, name = match.groups()
                if section not in spans:
                    continue
                start, end = spans[section]
                addr = start + int(offset, 16)
                if scope == "g":
                    size = int(size, 16)
                    if object_sizes.setdefault(name, size) != size:
                        raise SystemExit(f"{obj}: conflicting registered sizes for {name}")
                    if name in configured:
                        continue
                    if addr >= end or addr + size > end:
                        raise SystemExit(f"{obj}: {name} falls outside the registered {section} span")
                    if globals_found.setdefault(name, addr) != addr:
                        raise SystemExit(f"{obj}: conflicting registered addresses for {name}")
                elif "$" in name:
                    base, ordinal = name.rsplit("$", 1)
                    local.append((int(ordinal), base, addr))
                else:
                    statics[f"{key}_{name}"] = addr
            for i, (_, base, addr) in enumerate(sorted(local)):
                statics[f"{key}_l{i}_{base}"] = addr
    (GEN / "statics_missing.txt").write_text("".join(s + "\n" for s in missing))
    return globals_found, statics, object_sizes


def jobs(module=None):
    out = []
    for m in load_modules():
        if module and m.name != module:
            continue
        for src in m.sources:
            if src.endswith(".c"):
                out.append((src, str(GEN / "rewritten" / src)))
    return out


ERR = re.compile(r"^([^:]+):(\d+):\d+: error: (.*)$")


def check(path):
    r = subprocess.run(["clang", "-fsyntax-only"] + HOST_CFLAGS + [path], cwd=ROOT, capture_output=True, text=True)
    return [(path, m.group(3)) for m in map(ERR.match, r.stderr.splitlines()) if m]


OBJ = ROOT / "build" / "native" / "obj"


def compile_objects(outputs, jobs_n, *, full=True):
    """Each rewritten file compiled for arm64 (-O1); returns the objects
    built, prints the files that failed."""

    from references.preprocess import clang_fingerprint

    compile_command = ["clang", "-c", "-O1", "-g0", *HOST_CFLAGS]
    h = clang_fingerprint(compile_command, cwd=ROOT)
    for header in sorted((ROOT / "port" / "compat").glob("*.h")) + [GEN / "khdays_data_area.h"]:
        if header.exists():
            h.update(os.fsencode(header.relative_to(ROOT)) + b"\0")
            h.update(hashlib.sha256(header.read_bytes()).digest())
    stamp = OBJ / ".stamp"
    key = h.hexdigest()
    fresh = stamp.exists() and stamp.read_text() == key
    if not fresh:
        stamp.unlink(missing_ok=True)

    def one(path):
        source = Path(path)
        rel = source.relative_to(GEN / "rewritten")
        obj = OBJ / rel.with_suffix(".o")
        obj.parent.mkdir(parents=True, exist_ok=True)
        if fresh and obj.exists():
            info = source.stat()
            # A copy or restore can change the contents while preserving mtime.
            source_change = max(info.st_mtime_ns, info.st_ctime_ns)
            if obj.stat().st_mtime_ns >= source_change:
                return str(obj), ""
        pending = obj.with_name(f".{obj.name}.tmp")
        pending.unlink(missing_ok=True)
        try:
            result = subprocess.run(compile_command + [path, "-o", str(pending)],
                                    cwd=ROOT, capture_output=True, text=True)
            if result.returncode:
                return "", result.stderr[:500]
            pending.replace(obj)
            return str(obj), ""
        finally:
            pending.unlink(missing_ok=True)

    with ThreadPoolExecutor(jobs_n) as ex:
        res = list(ex.map(one, outputs))
    failed = [e for o, e in res if not o]
    if full and not failed:
        stamp.write_text(key)
    print("objects: %d built, %d failed" % (len(res) - len(failed), len(failed)))
    for e in failed[:10]:
        print("  " + e.splitlines()[0] if e else "")
    return [o for o, _ in res if o]


def report_symbols(objs):
    """What the objects leave undefined (the runtime and HAL must define it),
    and what more than one object defines."""
    defined, undefined = {}, {}
    for i in range(0, len(objs), 500):
        r = subprocess.run(["nm", "-g"] + objs[i:i + 500], capture_output=True, text=True)
        obj = None
        for line in r.stdout.splitlines():
            if line.endswith(":") and not line.startswith(" "):
                obj = line[:-1]
                continue
            parts = line.split()
            if len(parts) == 2 and parts[0] == "U":
                undefined.setdefault(parts[1], set()).add(obj)
            elif len(parts) == 3 and parts[1] in "TDBSC":
                defined.setdefault(parts[2], []).append(obj)
    missing = sorted(set(undefined) - set(defined))
    dups = sorted(n for n, os_ in defined.items() if len(os_) > 1)
    (ROOT / "build" / "native" / "undefined.txt").write_text(
        "".join("%s\t%d\n" % (n.lstrip("_"), len(undefined[n])) for n in missing))
    (ROOT / "build" / "native" / "duplicates.txt").write_text(
        "".join("%s\t%s\n" % (n.lstrip("_"), " ".join(defined[n])) for n in dups))
    print("symbols: %d defined, %d undefined (build/native/undefined.txt), %d defined twice"
          % (len(defined), len(missing), len(dups)))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("-j", type=int, default=4)
    ap.add_argument("--module")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--objects", action="store_true",
                    help="compile each rewritten file to build/native/obj and list what the runtime must define")
    args = ap.parse_args()
    GEN.parent.mkdir(parents=True, exist_ok=True)
    build = os.open(GEN.parent, os.O_RDONLY)
    try:
        # Match the directory lock held by build_runtime.sh.
        fcntl.flock(build, fcntl.LOCK_EX)
        return prepare_native(args)
    finally:
        os.close(build)


def prepare_native(args):
    from references.build import rewrite_all

    object_list = OBJ / "objects.txt"
    # Any rewrite can change the generated headers, including --module and --check.
    object_list.unlink(missing_ok=True)
    GEN.mkdir(parents=True, exist_ok=True)
    js = jobs(args.module)
    outputs, size = rewrite_all(js, program(args.module), GEN, processes=args.j)
    print("rewritten %d sources; data area %d bytes" % (len(outputs), size))
    stale = stale_repairs()
    if stale:
        print("abi_repairs.tsv has rows the sources no longer match (regenerate: abi_evidence.py,"
              " void_results.py, abi_repairs.py):\n  " + "\n  ".join(stale[:20]))
        return 1
    from functions import write_table
    from hal_functions import hal_functions
    total, native = write_table(GEN, outputs, hal_functions())
    print("function table: %d functions, %d with a native function (build/native/gen/ds_functions.c)"
          % (total, native))
    if args.objects:
        objs = compile_objects(outputs, args.j, full=not args.module)
        if len(objs) != len(outputs):
            return 1
        report_symbols(objs)
    if args.check:
        with ThreadPoolExecutor(args.j) as ex:
            errs = [e for r in ex.map(check, outputs) for e in r]
        (GEN / "check.txt").write_text("".join("%s: %s\n" % e for e in errs))
        print("arm64: %d errors in %d sources" % (len(errs), len({e[0] for e in errs})))
        for k, n in Counter(re.sub(r"'[^']*'", "X", e[1]) for e in errs).most_common(15):
            print("%6d  %s" % (n, k))
        if errs:
            return 1
    if args.objects and not args.module:
        pending = object_list.with_suffix(".tmp")
        pending.write_text("".join(str(Path(obj).relative_to(ROOT)) + "\n" for obj in objs))
        pending.replace(object_list)
    return 0


if __name__ == "__main__":
    sys.exit(main())
