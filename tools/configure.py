#!/usr/bin/env python3
"""Generate build.ninja for the DS target.

Pipeline: extract ROM -> delink (dsd) -> compile src/ and libs/ (mwccarm via
wibo) -> generate LCF (dsd) -> link (mwldarm) -> rom config + rom build (dsd)
-> fix header CRCs -> SHA-1 check.

Usage: python3 tools/configure.py && ninja
       python3 tools/configure.py --bugfix && ninja

The bugfix build defines BUGFIX and writes build/ffta2_usa_bugfix.nds.
"""
from __future__ import annotations
import argparse
import json
import re
import os
import shlex
import subprocess
import sys
from pathlib import Path

from lcf_abs import source_aliases
from mwcc_deps import ALWAYS, INCLUDE_INVENTORY, NAMESPACE

ROOT = Path(__file__).resolve().parent.parent
os.chdir(ROOT)

VERSION = "usa"
BASEROM = "baserom.nds"
TOOLS = "tools/bin"
WIBO = f"{TOOLS}/wibo"
DSD = f"{TOOLS}/dsd"
OBJDIFF = f"{TOOLS}/objdiff-cli"
MWCC_VERSION = "2.0/sp1p5"
MWCC_DIR = f"{TOOLS}/mwccarm/{MWCC_VERSION}"
CC = f"{MWCC_DIR}/mwccarm.exe"
OVERRIDES = "tools/compiler_overrides.txt"
CC_WRAPPER = "tools/cc_cache.py"
CC_DEPS = "tools/mwcc_deps.py"


def compiler_overrides() -> dict[str, str]:
    """FUNC -> mwccarm version for functions built with a non-default compiler."""
    path = Path(__file__).resolve().parent / "compiler_overrides.txt"
    out = {}
    if path.exists():
        for line in path.read_text().splitlines():
            parts = line.split("#")[0].split()
            if len(parts) == 2:
                out[parts[0]] = parts[1]
    return out
LD = f"{MWCC_DIR}/mwldarm.exe"
# Not sys.executable: build.ninja's commands must not depend on which
# python3 ran configure, or ninja rebuilds everything when another
# session (another interpreter) configures the same tree next.
PYTHON = "python3"

CONFIG = f"config/{VERSION}/arm9/config.yaml"
EXTRACT = f"extract/{VERSION}"
BUILD = f"build/{VERSION}"
ROM_OUT = "build/ffta2_usa.nds"
BUGFIX_ROM_OUT = "build/ffta2_usa_bugfix.nds"

CC_FLAGS = [
    "-O4,p",          # optimize for speed
    "-enum int",      # int-sized enums
    "-char signed",
    "-str noreuse",   # identical string literals are separate objects
    "-proc arm946e",
    "-gccext,on",
    "-fp soft",
    "-inline noauto", # inline only functions marked inline
    "-interworking",
    "-w off",
    "-sym on",
    "-gccinc",
    "-nolink",
    "-msgstyle gcc",
    "-lang=c",
]
# -nodead: overlays nothing references (ov015) would otherwise be stripped.
# No -map: the 4.8 MB link map is read by nothing, and one timed link under
# load took 1506 s with "-map closure,unused" against 1184 s without.
LD_FLAGS = ["-proc arm946e", "-nostdlib", "-interworking", "-nodead",
            "-msgstyle gcc", "-m Entry"]


def cc_cache_dir() -> str | None:
    """build/cc-cache of the main checkout (shared by its worktrees and the
    landing scratch trees; tools/cc_cache.py), or None with FFTA2_NO_CC_CACHE=1."""
    if os.environ.get("FFTA2_NO_CC_CACHE"):
        return None
    r = subprocess.run(["git", "-C", str(ROOT), "rev-parse", "--git-common-dir"], capture_output=True, text=True)
    main = (ROOT / r.stdout.strip()).resolve().parent if r.returncode == 0 else ROOT
    return str(main / "build" / "cc-cache")


def include_dirs() -> list[str]:
    dirs = ["include"]
    for base in ("libs",):
        for root, subdirs, _ in os.walk(base):
            dirs += [str(Path(root) / d) for d in subdirs if d == "include"]
    return dirs


def shell_literal(value: str) -> str:
    """Quote an argument that passes through Ninja and then the shell."""
    return shlex.quote(value).replace("$", "$$")


def sources() -> list[Path]:
    out = []
    for base in ("src", "libs"):
        for root, _, files in os.walk(base):
            for f in files:
                if f.endswith(".c") or f.endswith(".s"):
                    out.append(Path(root) / f)
    return sorted(out)


def registered_sources(srcs: list[Path], registered: set[str]) -> list[Path]:
    """Select exact source names: a C draft and .s can name the same object."""
    return [src for src in srcs if str(src) in registered]


def config_files(name: str) -> list[str]:
    return sorted(str(Path(r) / f) for r, _, fs in os.walk(f"config/{VERSION}") for f in fs if f == name)


class Ninja:
    def __init__(self):
        self.lines: list[str] = []

    def var(self, k, v):
        self.lines.append(f"{k} = {v}")

    def rule(self, name, command, **kw):
        self.lines.append(f"rule {name}")
        self.lines.append(f"  command = {command}")
        for k, v in kw.items():
            self.lines.append(f"  {k} = {v}")
        self.lines.append("")

    def build(self, outputs, rule, inputs=(), implicit=(), variables=None):
        esc = lambda p: str(p).replace("$", "$$").replace(" ", "$ ").replace(":", "$:")
        line = f"build {' '.join(esc(o) for o in outputs)}: {rule} {' '.join(esc(i) for i in inputs)}"
        if implicit:
            line += " | " + " ".join(esc(i) for i in implicit)
        self.lines.append(line)
        for k, v in (variables or {}).items():
            self.lines.append(f"  {k} = {v}")
        self.lines.append("")

    def text(self):
        return "\n".join(self.lines) + "\n"


ABS_SYMS = "build/abs_syms.txt"
LCF_ALIASES = "build/lcf_aliases.txt"


def write_lcf_symbols(srcs) -> None:
    """Collect source symbol directives and refresh changed LCF inputs."""
    names = set()
    aliases = {}
    for src in srcs:
        text = src.read_text(errors="replace")
        names.update(re.findall(r"\babs_[0-9a-f]{8}\b", text))
        for name, alias in source_aliases(src, text).items():
            if name in aliases:
                raise ValueError(f"{src}: duplicate linker alias {name}")
            aliases[name] = alias
    outputs = {
        ABS_SYMS: "".join(f"{n}\n" for n in sorted(names)),
        LCF_ALIASES: "".join(f"{name} {alias.base} {alias.offset:#x} {alias.object_name} {alias.section}\n"
                             for name, alias in sorted(aliases.items())),
    }
    for name, text in outputs.items():
        path = Path(name)
        path.parent.mkdir(parents=True, exist_ok=True)
        if not path.exists() or path.read_text() != text:
            path.write_text(text)


def main() -> int:
    parser = argparse.ArgumentParser(description="Generate build.ninja for the DS target.")
    parser.add_argument("--bugfix", action="store_true",
                        help=f"define BUGFIX and build {BUGFIX_ROM_OUT} without the matching check")
    args = parser.parse_args()
    for tool in (WIBO, DSD, CC, LD):
        if not Path(tool).exists():
            print(f"missing {tool}; run: python3 tools/setup.py", file=sys.stderr)
            return 1
    if not Path(f"{EXTRACT}/config.yaml").exists():
        subprocess.run([DSD, "rom", "extract", "--rom", BASEROM, "--output-path", EXTRACT], check=True)

    delinks = json.loads(subprocess.run([DSD, "json", "delinks", "--config-path", CONFIG],
                                        capture_output=True, text=True, check=True).stdout)
    delink_objs = sorted({f["delink_file"] for f in delinks["files"]})
    link_objs = [f["object_to_link"] for f in delinks["files"]]
    cfgs = config_files("delinks.txt") + config_files("symbols.txt") + config_files("relocs.txt")

    n = Ninja()
    cc_flags = CC_FLAGS.copy()
    if args.bugfix:
        cc_flags.append("-DBUGFIX=1")
    n.var("cc_flags", " ".join(cc_flags) + " " + " ".join(f"-i {shell_literal(d)}" for d in include_dirs()))
    n.var("cc", CC)
    cache = cc_cache_dir()
    n.rule("mwcc", f"{PYTHON} {CC_WRAPPER} --compile {NAMESPACE} {shell_literal(cache or '')} "
           f"{WIBO} $cc $cc_flags $extra_flags -c $in -o $out",
           description="mwcc $in", depfile="$out.d", deps="gcc")
    n.rule("mwcc_namespace", f"{PYTHON} {CC_WRAPPER} --write-namespace $out",
           description="scan MWCC include paths", restat="1")
    n.rule("mwasm", f"{WIBO} {MWCC_DIR}/mwasmarm.exe -proc arm5te $in -o $out",
           description="mwasm $in")
    n.rule("delink", f"{DSD} delink --config-path {CONFIG}", description="delink")
    n.rule("lcf", f"{DSD} lcf --config-path {CONFIG} && {PYTHON} tools/lcf_abs.py "
                  f"{delinks['arm9_lcf_file']} {ABS_SYMS} {LCF_ALIASES} "
                  f"{Path(CONFIG).with_name('delinks.txt')} {Path(CONFIG).with_name('overlays')}", description="lcf")
    n.rule("mwld", f"{WIBO} {LD} {' '.join(LD_FLAGS)} @{delinks['arm9_objects_file']} "
                   f"{delinks['arm9_lcf_file']} -o $out", description="link")
    n.rule("rom_config", f"{DSD} rom config --elf $in --config {CONFIG}", description="rom config")
    n.rule("rom_build", f"{DSD} rom build --config $in --rom $out && {PYTHON} tools/fix_header.py $out",
           description="rom build")
    n.rule("check", f"{DSD} check modules --config-path {CONFIG} --fail && {PYTHON} tools/check.py $in",
           description="check")
    reconfigure = f"{PYTHON} tools/configure.py" + (" --bugfix" if args.bugfix else "")
    if cache is None:
        reconfigure = "FFTA2_NO_CC_CACHE=1 " + reconfigure
    n.rule("configure", reconfigure, generator="1", description="configure")

    n.build([ALWAYS], "phony")
    n.build([NAMESPACE, INCLUDE_INVENTORY], "mwcc_namespace", inputs=[ALWAYS], implicit=[CC_WRAPPER, CC_DEPS])
    n.build(["build.ninja"], "configure",
            implicit=["tools/configure.py", "tools/lcf_abs.py", CC_DEPS, INCLUDE_INVENTORY,
                      OVERRIDES, *cfgs, *map(str, sources())])
    n.build(delink_objs, "delink", inputs=cfgs, implicit=[f"{EXTRACT}/config.yaml", DSD])
    n.build([delinks["arm9_lcf_file"], delinks["arm9_objects_file"]], "lcf",
            inputs=config_files("delinks.txt"), implicit=[ABS_SYMS, LCF_ALIASES, "tools/lcf_abs.py"])

    # Only registered (complete) files are built; unmatched drafts may sit in src/.
    wanted = set(link_objs)
    built_sources = registered_sources(sources(), {f["name"] for f in delinks["files"]})
    # MWCC supplies per-object header dependencies. The namespace stamp
    # handles additions and removals that can change how includes resolve.
    write_lcf_symbols(src for src in built_sources if f"{BUILD}/{src.with_suffix('.o')}" in wanted)
    overrides = compiler_overrides()
    for src in built_sources:
        obj = f"{BUILD}/{src.with_suffix('.o')}"
        if obj not in wanted:
            continue
        variables = {}
        if src.name.endswith(".thumb.c"):
            variables["extra_flags"] = "-thumb"
        version = overrides.get(src.name.split(".")[0])
        cc = CC
        if version:
            cc = variables["cc"] = f"{TOOLS}/mwccarm/{version}/mwccarm.exe"
        if src.suffix == ".s":
            n.build([obj], "mwasm", inputs=[str(src)], implicit=[WIBO, f"{MWCC_DIR}/mwasmarm.exe"])
        else:
            n.build([obj], "mwcc", inputs=[str(src)], implicit=[WIBO, cc, CC_WRAPPER, CC_DEPS, NAMESPACE],
                    variables=variables or None)

    # A registered object whose source is gone has no rule. A fresh tree then
    # fails at link; a reused one would link the old object, so stop here.
    built = {f"{BUILD}/{src.with_suffix('.o')}" for src in built_sources} | set(delink_objs)
    missing = [o for o in link_objs if o not in built]
    if missing:
        print(f"no source for {len(missing)} registered object(s): " + " ".join(missing[:5]), file=sys.stderr)
        return 1

    elf = f"{BUILD}/arm9.o"
    n.build([elf], "mwld", inputs=link_objs,
            implicit=[delinks["arm9_lcf_file"], delinks["arm9_objects_file"], WIBO, LD])
    rom_cfg = f"{BUILD}/build/rom_config.yaml"
    n.build([rom_cfg], "rom_config", inputs=[elf])
    rom_out = BUGFIX_ROM_OUT if args.bugfix else ROM_OUT
    n.build([rom_out], "rom_build", inputs=[rom_cfg], implicit=[DSD, "tools/fix_header.py"])
    if args.bugfix:
        n.lines.append(f"default {rom_out}")
    else:
        n.build(["check"], "check", inputs=[rom_out])
        n.lines.append("default check")
    Path("build.ninja").write_text(n.text())
    print(f"wrote build.ninja ({len(sources())} sources, {len(link_objs)} link objects)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
