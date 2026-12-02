#!/usr/bin/env python3
"""List the code bytes that no registered source covers (dsd "gap" objects).

    gaps.py [--all-sections] [--hex] [--asm]

Read-only: it reads config/ and extract/ and prints to stdout; it writes
nothing. For every module (main, itcm, dtcm, ov000-ov017) it reads the
module's delinks.txt under config/usa/arm9/: the header gives each section
(start, end, kind), and every registered source lists the ranges it owns.
A gap is a maximal run of bytes in a kind:code section (.text) that no
registered source covers (dsd delinks the uncovered bytes as
_dsd_gap@MODULE_N.o objects; for .text their count and sizes match these
gaps). Each gap is checked against

  symbols   the module's symbols.txt: any symbol starting in the gap or
            spanning into it (function, data or label);
  relocs    every relocs.txt: relocations whose `to:` lands in the gap
            (refs_to) or whose `from:` lies in it (refs_from);
  scan      the ROM images in extract/usa/ (arm9.bin at 0x02000000,
            itcm/dtcm .bin at their .yaml base_address, overlays at their
            overlays.yaml base_address, arm7.bin at arm7.yaml's): every
            pc-relative ldr/adr and direct b/bl/blx in every function of
            every ARM9 module whose target is in the gap, and every aligned
            word in any image (ARM7 included) whose value, or value & ~1, is
            in the gap. A word hit is only a candidate: it may be a constant
            that happens to look like an address. Check it in the
            disassembly.

and given a class by these rules, in order:

  zero-pad          all bytes 0x00
  nop-pad           ARM nops (0xe1a00000) or Thumb nops (0x46c0), optionally
                    mixed with zero words/halfwords
  secure-area       main, inside its first 0x800 bytes (the ARM9 secure
                    area). The 16-byte header at the start is checked: the
                    u16 at +0xe against CRC-16 (init 0xffff, poly 0xa001)
                    of +0x10..+0x800, printed as a note.
  pc-loaded-data    some function loads from the gap pc-relative (ldr/adr)
  referenced-data   a reloc or a word in some image points into the gap
  unreferenced-arm  every word has condition AL (0xe) and nothing refers
                    to the gap (looks like ARM code no one reaches)
  other             none of the above

The rules are a first cut; the classes in docs/research/gap-blobs.md were
checked by hand against the disassembly. Prints one tab-separated row per
gap (module, section, start, end, size, class, symbols, refs_to,
refs_from, scan), then totals by module and by class. --all-sections also
lists uncovered bytes of the non-code sections (no scan for those).
--hex prints each gap as little-endian words. --asm disassembles each
non-padding gap with arm-none-eabi-objdump (ARM; Thumb when fewer than
half its words have condition AL). Python 3.9+, stdlib only.
"""
from __future__ import annotations

import argparse
import re
import subprocess
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CFG = ROOT / "config" / "usa" / "arm9"
EXT = ROOT / "extract" / "usa"

SEC_RE = re.compile(r"^\s+(\.\S+)\s+start:0x([0-9a-fA-F]+)\s+end:0x([0-9a-fA-F]+)(?:\s+kind:(\S+))?")
SYM_RE = re.compile(r"^(\S+)\s+kind:(\w+)(?:\(([^)]*)\))?\s+addr:0x([0-9a-fA-F]+)")
REL_RE = re.compile(r"^from:0x([0-9a-fA-F]+)\s+kind:(\S+)\s+to:0x([0-9a-fA-F]+)(?:\s+add:\S+)?\s+module:(\S+)")


def modules():
    """(name, config dir) for every ARM9 module."""
    out = [("main", CFG), ("itcm", CFG / "itcm"), ("dtcm", CFG / "dtcm")]
    for d in sorted((CFG / "overlays").iterdir()):
        if (d / "delinks.txt").exists():
            out.append((d.name, d))
    return out


def parse_delinks(path: Path):
    """(header sections {name: (start, end, kind)}, owned ranges [(sec, start, end, source)])."""
    header = {}
    owned = []
    cur = None
    in_header = True
    for line in path.read_text().splitlines():
        if not line.strip():
            in_header = False
            continue
        m = SEC_RE.match(line)
        if in_header:
            if m:
                header[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16), m.group(4))
            continue
        if not line.startswith(" "):
            cur = line.rstrip(":")
            continue
        if m and cur:
            owned.append((m.group(1), int(m.group(2), 16), int(m.group(3), 16), cur))
    return header, owned


def parse_symbols(path: Path):
    """[(addr, size, name, kind, mode)]."""
    syms = []
    for line in path.read_text().splitlines():
        m = SYM_RE.match(line)
        if not m:
            continue
        params = m.group(3) or ""
        sm = re.search(r"size=0x([0-9a-fA-F]+)", params)
        mode = "thumb" if "thumb" in params else ("arm" if "arm" in params else "")
        syms.append((int(m.group(4), 16), int(sm.group(1), 16) if sm else 0, m.group(1), m.group(2), mode))
    return syms


def parse_relocs(path: Path, module: str):
    """[(from, kind, to, target module field, source module)]."""
    out = []
    if path.exists():
        for line in path.read_text().splitlines():
            m = REL_RE.match(line)
            if m:
                out.append((int(m.group(1), 16), m.group(2), int(m.group(3), 16), m.group(4), module))
    return out


def targets(field: str, module: str) -> bool:
    """True when a relocs.txt `module:` field (main, itcm, dtcm, overlay(N),
    overlays(a,b,...)) names this module."""
    if field == module:
        return True
    m = re.match(r"overlays?\(([\d,]+)\)$", field)
    if m and module.startswith("ov"):
        return int(module[2:]) in [int(x) for x in m.group(1).split(",")]
    return False


def yaml_int(text: str, key: str) -> int:
    m = re.search(rf"^\s*{key}:\s*(\d+)", text, re.M)
    return int(m.group(1)) if m else 0


def images():
    """module -> (base address, image path, bytes); includes arm7."""
    img = {}
    for name, d in (("main", "arm9/arm9"), ("itcm", "arm9/itcm"), ("dtcm", "arm9/dtcm"), ("arm7", "arm7/arm7")):
        p = EXT / f"{d}.bin"
        img[name] = (yaml_int((EXT / f"{d}.yaml").read_text(), "base_address"), p, p.read_bytes())
    ov = (EXT / "arm9_overlays" / "overlays.yaml").read_text()
    for block in re.split(r"^\s*-\s+id:", ov, flags=re.M)[1:]:
        oid = int(block.split()[0])
        p = EXT / "arm9_overlays" / re.search(r"file_name:\s*(\S+)", block).group(1)
        img[f"ov{oid:03d}"] = (yaml_int(block, "base_address"), p, p.read_bytes())
    return img


def uncovered(start: int, end: int, ranges):
    """Maximal sub-ranges of [start, end) not covered by ranges."""
    out = []
    pos = start
    for s, e in sorted(ranges):
        if e <= pos:
            continue
        if s > pos:
            out.append((pos, min(s, end)))
        pos = max(pos, e)
        if pos >= end:
            break
    if pos < end:
        out.append((pos, end))
    return [(s, e) for s, e in out if e > s]


def words(data: bytes):
    return [int.from_bytes(data[i:i + 4], "little") for i in range(0, len(data) - 3, 4)]


def crc16(data: bytes, crc: int = 0xFFFF) -> int:
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = (crc >> 1) ^ 0xA001 if crc & 1 else crc >> 1
    return crc


def classify(r, base: int, blob: bytes) -> str:
    data = r["data"]
    if not any(data):
        return "zero-pad"
    if len(data) % 4 == 0:
        w = words(data)
        if all(x in (0xE1A00000, 0) for x in w) and 0xE1A00000 in w:
            return "nop-pad"
    if len(data) % 2 == 0:
        h = [int.from_bytes(data[i:i + 2], "little") for i in range(0, len(data), 2)]
        if all(x in (0x46C0, 0) for x in h) and 0x46C0 in h:
            return "nop-pad"
    if r["module"] == "main" and r["end"] <= base + 0x800:
        if r["start"] == base:
            stored = int.from_bytes(blob[0xE:0x10], "little")
            r["note"] = (f"secure-area header: u16@+0xe=0x{stored:04x}, "
                         f"crc16(+0x10..+0x800)=0x{crc16(blob[0x10:0x800]):04x}")
        return "secure-area"
    if any(h.startswith(("ldr-pc", "adr")) for h in r["scan"]):
        return "pc-loaded-data"
    if r["ref_to"] or any(h.startswith("word") for h in r["scan"]):
        return "referenced-data"
    w = words(data)
    if w and all((x >> 28) == 0xE for x in w) and not r["scan"]:
        return "unreferenced-arm"
    return "other"


def sext(v: int, bits: int) -> int:
    return v - (1 << bits) if v & (1 << (bits - 1)) else v


def code_refs(addr: int, data: bytes, thumb: bool):
    """(from, how, target) for every pc-relative load/adr and direct branch
    in a function body. Literal-pool words are decoded too, so a hit must be
    checked against the disassembly."""
    out = []
    if not thumb:
        for i in range(0, len(data) - 3, 4):
            w = int.from_bytes(data[i:i + 4], "little")
            pc = addr + i + 8
            if (w & 0x0F7F0000) == 0x051F0000:          # ldr rd, [pc, #+-imm12]
                off = w & 0xFFF
                out.append((addr + i, "ldr-pc", pc + off if w & (1 << 23) else pc - off))
            elif (w & 0x0FFF0000) in (0x028F0000, 0x024F0000):   # add/sub rd, pc, #imm
                rot = ((w >> 8) & 0xF) * 2
                imm = w & 0xFF
                imm = ((imm >> rot) | (imm << (32 - rot))) & 0xFFFFFFFF if rot else imm
                out.append((addr + i, "adr", pc + imm if (w & 0x00F00000) == 0x00800000 else pc - imm))
            elif (w & 0x0E000000) == 0x0A000000:        # b/bl/blx imm
                t = pc + sext(w & 0xFFFFFF, 24) * 4
                if (w >> 28) == 0xF:
                    out.append((addr + i, "blx", t + ((w >> 24) & 1) * 2))
                else:
                    out.append((addr + i, "bl" if w & (1 << 24) else "b", t))
    else:
        i = 0
        while i < len(data) - 1:
            h = int.from_bytes(data[i:i + 2], "little")
            pc = addr + i + 4
            if (h & 0xF800) == 0x4800:
                out.append((addr + i, "ldr-pc", (pc & ~3) + (h & 0xFF) * 4))
            elif (h & 0xF800) == 0xA000:
                out.append((addr + i, "adr", (pc & ~3) + (h & 0xFF) * 4))
            elif (h & 0xF800) == 0xE000:
                out.append((addr + i, "b", pc + sext(h & 0x7FF, 11) * 2))
            elif (h & 0xF000) == 0xD000 and (h & 0x0F00) < 0x0E00:
                out.append((addr + i, "bcc", pc + sext(h & 0xFF, 8) * 2))
            elif (h & 0xF800) == 0xF000 and i + 3 < len(data):
                h2 = int.from_bytes(data[i + 2:i + 4], "little")
                if (h2 & 0xE800) == 0xE800:
                    t = pc + (sext(h & 0x7FF, 11) << 12) + ((h2 & 0x7FF) << 1)
                    if (h2 & 0xF800) == 0xE800:
                        t &= ~3
                    out.append((addr + i, "bl" if (h2 & 0xF800) == 0xF800 else "blx", t))
                    i += 4
                    continue
            i += 2
    return out


def scan_refs(img, mods, gaps):
    """gap (module, start, end) -> list of code and word hits (see docstring)."""
    hits = defaultdict(list)
    lo = min(g[1] for g in gaps) if gaps else 0
    hi = max(g[2] for g in gaps) if gaps else 0
    for name, d in mods:
        base, _, blob = img[name]
        for (a, sz, n, k, mode) in parse_symbols(d / "symbols.txt"):
            if k != "function" or not sz or not (base <= a < base + len(blob)):
                continue
            for frm, how, t in code_refs(a, blob[a - base:a - base + sz], mode == "thumb"):
                if not lo <= t < hi:
                    continue
                for g in gaps:
                    if g[1] <= t < g[2] and (g[0] == name or how in ("b", "bl", "blx")):
                        hits[g].append(f"{how}@{name}:{frm:08x}({n})->{t:08x}")
    for name, (base, _, blob) in img.items():
        for i in range(0, len(blob) - 3, 4):
            raw = int.from_bytes(blob[i:i + 4], "little")
            v = raw & ~1
            if not lo <= v < hi:
                continue
            for g in gaps:
                if g[1] <= v < g[2] and not (g[0] == name and g[1] <= base + i < g[2]):
                    hits[g].append(f"word@{name}:{base + i:08x}={raw:08x}")
    return hits


def disasm(path: Path, base: int, start: int, end: int, thumb: bool) -> str:
    cmd = ["arm-none-eabi-objdump", "-D", "-b", "binary", "-m", "arm", f"--adjust-vma=0x{base:x}",
           f"--start-address=0x{start:x}", f"--stop-address=0x{end:x}"]
    if thumb:
        cmd += ["-M", "force-thumb"]
    try:
        out = subprocess.run(cmd + [str(path)], capture_output=True, text=True, check=True).stdout
    except (OSError, subprocess.CalledProcessError) as exc:
        return f"    (objdump failed: {exc})"
    return "\n".join(l for l in out.splitlines() if re.match(r"^\s+[0-9a-f]+:", l))


def collect(all_sections: bool):
    img = images()
    mods = modules()
    relocs = []
    for name, d in mods:
        relocs += parse_relocs(d / "relocs.txt", name)
    rows = []
    for name, d in mods:
        header, owned = parse_delinks(d / "delinks.txt")
        syms = parse_symbols(d / "symbols.txt")
        base, _, blob = img[name]
        for sec, (s0, e0, kind) in header.items():
            if e0 <= s0 or (kind != "code" and not all_sections):
                continue
            for gs, ge in uncovered(s0, e0, [(s, e) for (sn, s, e, _) in owned if sn == sec]):
                rows.append({
                    "module": name, "section": sec, "kind": kind, "start": gs, "end": ge,
                    "size": ge - gs, "data": blob[gs - base:ge - base] if kind != "bss" else b"",
                    "syms": [(a, n) for (a, sz, n, k, m) in syms if gs <= a < ge or (sz and a < gs < a + sz)],
                    "ref_to": [r for r in relocs if gs <= r[2] < ge and targets(r[3], name)],
                    "ref_from": [r for r in relocs if r[4] == name and gs <= r[0] < ge],
                    "scan": [],
                })
    code = [(r["module"], r["start"], r["end"]) for r in rows if r["kind"] == "code"]
    hits = scan_refs(img, mods, code)
    for r in rows:
        r["scan"] = hits.get((r["module"], r["start"], r["end"]), [])
        base, _, blob = img[r["module"]]
        r["class"] = classify(r, base, blob) if r["data"] else "bss"
    return rows, img


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--all-sections", action="store_true", help="also list non-code sections")
    ap.add_argument("--hex", action="store_true", help="print each gap as little-endian words")
    ap.add_argument("--asm", action="store_true", help="disassemble non-padding gaps")
    a = ap.parse_args()
    rows, img = collect(a.all_sections)
    print("module\tsection\tstart\tend\tsize\tclass\tsymbols\trefs_to\trefs_from\tscan")
    for r in rows:
        cols = [r["module"], r["section"], f"0x{r['start']:08x}", f"0x{r['end']:08x}", str(r["size"]),
                r["class"],
                ",".join(f"{n}@{x:08x}" for (x, n) in r["syms"]) or "-",
                ",".join(f"{k}:{f:08x}->{t:08x}" for (f, k, t, _, _) in r["ref_to"]) or "-",
                ",".join(f"{k}:{f:08x}->{t:08x}" for (f, k, t, _, _) in r["ref_from"]) or "-",
                ",".join(r["scan"]) or "-"]
        print("\t".join(cols))
        if "note" in r:
            print("    " + r["note"])
        if a.hex and r["data"]:
            print("    " + " ".join(f"{w:08x}" for w in words(r["data"])))
        if a.asm and r["data"] and r["class"] not in ("zero-pad", "nop-pad"):
            w = words(r["data"])
            thumb = sum(1 for x in w if (x >> 28) == 0xE) * 2 < len(w)
            base, path, _ = img[r["module"]]
            print(disasm(path, base, r["start"], r["end"], thumb))
    for title, keyf in (("module", lambda r: r["module"]), ("class", lambda r: r["class"])):
        tot = defaultdict(lambda: [0, 0])
        for r in rows:
            tot[(r["kind"], keyf(r))][0] += 1
            tot[(r["kind"], keyf(r))][1] += r["size"]
        print(f"\n# by {title} (kind, {title}, gaps, bytes)")
        for k in sorted(tot):
            print(f"{k[0]}\t{k[1]}\t{tot[k][0]}\t{tot[k][1]}")
    code = [r for r in rows if r["kind"] == "code"]
    print(f"\n# code total: {len(code)} gaps, {sum(r['size'] for r in code)} bytes")


if __name__ == "__main__":
    main()
