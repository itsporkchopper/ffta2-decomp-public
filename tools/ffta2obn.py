#!/usr/bin/env python3
"""Display resources: .ebn record trees and .obn image files.

docs/formats/ebn-obn.md gives the field tables with the src file:line of
every read; this tool mirrors them.

  .ebn   u16 +0x0 (no reader), u16 +0x2 record array offset / 16
         (Graphics_GetDisplayResourceNodeArray.c:4), f32 +0x4 duration,
         then 0x3c-byte records: tree links, keyframe links and keyframe
         values (Graphics_BuildDisplayInstanceTree.c,
         Graphics_TraverseAnimatedDisplayNodes.c)
  .obn   u16 texel offset, size, palette offset, size (all / 16), u32
         entry table offset, u32 entry count; entries are a colour count,
         a texel format selector, palette and texel offsets and a list of
         s16 rectangles (Graphics_GetDisplayResourceEntry.c,
         Graphics_DrawDisplayNodeTextureRects.c)

The file set is what the code names: the path formats and the name table
in ARM9 (read from the ROM at their symbols) expanded with the four
Language_GetResourceCode codes, each .ebn checked against the .obn the
code loads with it. `check` also scans every other pc.bin entry and every
idx/pak entry for the same layout and reports those as unnamed.

    ffta2obn.py list            one line per named file
    ffta2obn.py info PATH|ID    parsed header, records or entries
    ffta2obn.py check           acceptance; exit 1 on any failure
    ffta2obn.py png [OUTDIR]    one PNG per .obn entry (default build/obn)

Files are read through tools/ffta2fs.py. Only `png` writes, and only under
OUTDIR. Images: the selector picks the GX texture format (textureFormat,
put in TEXIMAGE_PARAM bits 26-28: Graphics_DrawDisplayNodeTextureRects.c
:109-130 and GraphicsCommandPrimitiveQueueRuntime.c:737-738). The code
reads texels rectangle by rectangle (Graphics_DrawDisplayNodeTextureRects.c
:158-196) and each rectangle is placed at its x, y. How the hardware
turns a format's texels into colours (format 2: 2-bit, 3: 4-bit, 4: 8-bit
palette indices, low bits first; 1: A3I5; 6: A5I3) is external (GBATEK),
not established by this repository.
"""

import os
import re
import struct
import sys
from collections import Counter

TOOLS = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(TOOLS)
if TOOLS not in sys.path:
    sys.path.insert(0, TOOLS)
import ffta2fs  # noqa: E402

LANG_SYMBOLS = ["gLanguageResourceCodeUs", "gLanguageResourceCodeDe",
                "gLanguageResourceCodeEs", "gLanguageResourceCodeFr"]  # Language_GetResourceCode.c:12-22

# (loader source, ebn path pointer, obn path pointer). A pointer is
# (symbol, byte offset) of a word that holds the string's address, or
# (symbol, None) when the symbol is the string itself.
SHARED = "gUiWindowSharedTextChoiceAndSequenceStorage"
PAIRS = [
    ("UiWindow_BuildEntryTitleSequence.c:26-27", (SHARED, 0x08), (SHARED, 0x0c)),
    ("UiWindow_BuildBattleStartBannerSequence.c:32-33", (SHARED, 0x10), (SHARED, 0x14)),
    ("UiWindow_BuildBattleStartTextSequence.c:41-42", (SHARED, 0x18), (SHARED, 0x1c)),
    ("UiWindow_BuildTimedBattleStartSequence.c:40-41", (SHARED, 0x20), (SHARED, 0x24)),
    ("UiWindow_BuildGameOverSequence.c:46-47", (SHARED, 0x48), (SHARED, 0x4c)),
    ("BattleVisual_RunUnitPresentationSequence.c:72-75",
     ("gBattleVisualUnitPresentationNodeResourcePathFormatStorage", None),
     ("gBattleVisualUnitPresentationImageResourcePathFormatStorage", None)),
]
# battle/st_num/%s/%s with the 8 names (BattleVisual_LoadIndicatorDisplayResources.c:39);
# ebn index -> obn index from the BattleVisual_CreateDisplayInstance callers.
ST_FORMAT = "gBattleVisualIndicatorResourcePathFormatStorage"
ST_NAMES = "gBattleVisualIndicatorResourceNames"
ST_LOADER = "BattleVisual_LoadIndicatorDisplayResources.c:39-43"
ST_PAIRS = [
    ("BattleVisual_CreateNumericDisplayInstance.c:18-19", 0, 5),
    ("BattleVisual_CreateNumericDisplayInstance.c:18-19", 1, 5),
    ("BattleVisual_CreatePositionedResourceDisplay.c:26-39", 2, 6),
    ("BattleVisual_CreatePositionedResourceDisplay.c:26-39", 3, 6),
    ("BattleVisual_CreatePositionedResourceDisplay.c:23-39", 4, 6),
    ("BattleVisual_CreatePositionedResourceDisplay.c:23-39", 7, 6),
]

REC = 0x3c          # Graphics_GetDisplayResourceNode.c:6
NONE16 = 0xffff     # Graphics_GetDisplayResourceNode.c:5
NONE32 = 0xffffffff
LINKS = [(0x2c, "child"), (0x30, "sibling"), (0x34, "next_keyframe"), (0x38, "variant")]
# ebn word 0 bits with a reader; the rest have none (docs/formats/ebn-obn.md).
READ_BITS = set(range(0, 16)) | {23, 24, 26}
# Selector -> (textureFormat, transparentPaletteZero, texel bytes = w*h*num/den)
# (Graphics_DrawDisplayNodeTextureRects.c:109-130, 160-170;
# Graphics_CalculateDisplayTextureBytes.c:8-14).
FORMATS = {0: (2, 1, 1, 4), 1: (3, 1, 1, 2), 2: (4, 1, 1, 1), 3: (1, 0, 1, 1), 4: (6, 0, 1, 1)}


def u16(b, o):
    return struct.unpack_from("<H", b, o)[0]


def u32(b, o):
    return struct.unpack_from("<I", b, o)[0]


def f32(b, o):
    return struct.unpack_from("<f", b, o)[0]


# ------------------------------------------------------------ the file set


def symbol_addrs():
    out = {}
    for line in open(os.path.join(ROOT, "config", "usa", "arm9", "symbols.txt")):
        m = re.match(r"(\S+)\s.*addr:(0x[0-9a-fA-F]+)", line)
        if m:
            out[m.group(1)] = int(m.group(2), 16)
    return out


def cstr(a9, off):
    end = a9.index(b"\0", off)
    return a9[off:end].decode("ascii")


def named_files(fs):
    """[(path, kind, loader, paired path, pairing source)] for every file
    the code names, plus the language codes."""
    syms = symbol_addrs()
    a9 = fs.rom.arm9()
    base = u32(fs.rom.data, 0x28)

    def string(ptr):
        sym, off = ptr
        a = syms[sym]
        if off is not None:
            a = u32(a9, a - base + off)
        return cstr(a9, a - base)

    langs = [cstr(a9, syms[s] - base) for s in LANG_SYMBOLS]
    pairs = [(src, src, string(e), string(o)) for src, e, o in PAIRS]
    fmt = cstr(a9, syms[ST_FORMAT] - base)
    names = [cstr(a9, u32(a9, syms[ST_NAMES] - base + 4 * i) - base) for i in range(8)]
    for src, ei, oi in ST_PAIRS:
        pairs.append((ST_LOADER, src, fmt.replace("%s", "{}").format("%s", names[ei]),
                      fmt.replace("%s", "{}").format("%s", names[oi])))
    out, seen = [], set()
    for loader, src, e, o in pairs:
        for lang in langs:
            ep, op = e % lang, o % lang
            if ep not in seen:
                seen.add(ep)
                out.append((ep, "ebn", loader, op, src))
            if op not in seen:
                seen.add(op)
                out.append((op, "obn", loader, None, None))
    return out, langs


# ------------------------------------------------------------ parsers


class Parsed(object):
    def __init__(self, kind, data):
        self.kind, self.data = kind, data
        self.fail = []          # layout violations
        self.cover = bytearray(len(data))  # 1 field with a reader, 2 field without, 3 padding
        self.info = {}

    def mark(self, off, n, how=1):
        for i in range(max(0, off), min(len(self.data), off + n)):
            if self.cover[i] == 0:
                self.cover[i] = how

    def counts(self):
        c = Counter(self.cover)
        return c[1], c[2], c[3], c[0]


def parse_ebn(data, obn_count=None):
    p = Parsed("ebn", data)
    if len(data) < 8:
        p.fail.append("shorter than the 8-byte header")
        return p
    n, arr16, dur = u16(data, 0), u16(data, 2), f32(data, 4)
    arr = arr16 * 16
    p.info.update(records=n, array=arr, duration=dur)
    p.mark(0, 2, 2)
    p.mark(2, 2)
    p.mark(4, 4)
    p.mark(8, arr - 8, 2)
    if arr < 8:
        p.fail.append("record array at 0x%x inside the header" % arr)
    if (len(data) - arr) % REC or len(data) < arr:
        p.fail.append("size 0x%x is not 0x%x + k*0x3c" % (len(data), arr))
        return p
    k = (len(data) - arr) // REC
    if k != n:
        p.fail.append("+0x0 count %d, size gives %d records" % (n, k))
    p.info["embedded_name"] = data[8:arr].split(b"\0")[0].decode("latin-1") if arr > 8 else ""
    recs = []
    for i in range(k):
        o = arr + i * REC
        r = {"w0": u32(data, o), "entry": u32(data, o + 0x20)}
        for off, name in LINKS:
            r[name] = u16(data, o + off)
            r["back_%x" % (off + 2)] = u16(data, o + off + 2)
        r["variant_id"] = struct.unpack_from("<h", data, o + 0x16)[0]
        r["time"] = f32(data, o + 0x28)
        recs.append(r)
        p.mark(o, 0x1a)
        p.mark(o + 0x1a, 2, 2)
        p.mark(o + 0x1c, 0x10)
        for off, _ in LINKS:
            p.mark(o + off, 2)
            p.mark(o + off + 2, 2, 2)
    p.info["recs"] = recs
    bits = Counter()
    for i, r in enumerate(recs):
        for off, name in LINKS:
            v = r[name]
            if v != NONE16 and v >= k:
                p.fail.append("record %d %s %d out of range" % (i, name, v))
        for b in range(32):
            if r["w0"] >> b & 1 and b not in READ_BITS:
                bits[b] += 1
        mode = r["w0"] >> 5 & 15
        if mode > 4:
            p.fail.append("record %d palette effect mode %d" % (i, mode))
        if obn_count is not None:
            hidden = r["w0"] >> 26 & 1
            if r["entry"] == NONE32:
                if not hidden:
                    p.fail.append("record %d has no entry but bit 26 clear" % i)
            elif r["entry"] >= obn_count:
                p.fail.append("record %d entry %d >= %d" % (i, r["entry"], obn_count))
    p.info["unread_bits"] = bits
    if p.fail:
        return p
    # Walks from record 0 (Graphics_BuildDisplayInstanceNodes.c:7) with a
    # cycle guard; every record should be reached.
    seen = set()
    stack = [0] if k else []
    while stack:
        i = stack.pop()
        if i in seen:
            continue
        seen.add(i)
        for _, name in LINKS:
            v = recs[i][name]
            if v != NONE16:
                stack.append(v)
    for _, name in LINKS:
        for start in range(k):
            walk, i = set(), start
            while i != NONE16:
                if i in walk:
                    p.fail.append("%s chain from record %d loops" % (name, start))
                    break
                walk.add(i)
                i = recs[i][name]
    p.info["unreachable"] = k - len(seen)
    # The four u16 after each link: compare with the inverse of that link.
    inv_ok = Counter()
    for off, name in LINKS:
        inv = {}
        for i, r in enumerate(recs):
            if r[name] != NONE16:
                inv[r[name]] = i
        for j, r in enumerate(recs):
            inv_ok[r["back_%x" % (off + 2)] == inv.get(j, NONE16)] += 1
    p.info["backlink_inverse"] = inv_ok
    return p


def texel_bytes(fmt, rects):
    num, den = FORMATS[fmt][2], FORMATS[fmt][3]
    return sum(w * h for _, _, w, h in rects) * num // den


def texel_bytes_fx(fmt, rects):
    # Graphics_CalculateDisplayTextureBytes.c:9-24, as written.
    k = {0: 0x400, 1: 0x800}.get(fmt, 0x1000)
    s = sum(w * h for _, _, w, h in rects)
    return (((s << 12) * k + 0x800) >> 12) >> 12


def parse_obn(data):
    p = Parsed("obn", data)
    if len(data) < 0x10:
        p.fail.append("shorter than the 0x10-byte header")
        return p
    t16, ts16, p16, ps16, eo, ec = struct.unpack_from("<HHHHII", data, 0)
    to, ts, po, ps = t16 * 16, ts16 * 16, p16 * 16, ps16 * 16
    p.info.update(texel_offset=to, texel_size=ts, palette_offset=po, palette_size=ps,
                  table=eo, entries=ec)
    p.mark(0, 0x10)
    for name, a, n in (("texel", to, ts), ("palette", po, ps)):
        if a + n > len(data):
            p.fail.append("%s block 0x%x+0x%x past the end" % (name, a, n))
    p.mark(to, ts)
    p.mark(po, ps)
    if eo + 2 * ec > len(data):
        p.fail.append("entry table 0x%x+%d*2 past the end" % (eo, ec))
        return p
    p.mark(eo, 2 * ec)
    # Order seen in every file: header, texels, palette, table, entries.
    if to != 0x10 or po != to + ts or eo != po + ps:
        p.fail.append("blocks not back to back (texels 0x%x, palette 0x%x, table 0x%x)" % (to, po, eo))
    ents, tex_used, pal_used = [], bytearray(ts), bytearray(ps)
    for i in range(ec):
        a = eo + u16(data, eo + 2 * i)
        if a + 8 > len(data):
            p.fail.append("entry %d at 0x%x past the end" % (i, a))
            continue
        cc, fmt, pof16, tof16, rc = struct.unpack_from("<BBHHh", data, a)
        if rc < 0 or a + 8 + 8 * rc > len(data):
            p.fail.append("entry %d: %d rectangles past the end" % (i, rc))
            continue
        rects = [struct.unpack_from("<hhhh", data, a + 8 + 8 * j) for j in range(rc)]
        p.mark(a, 8 + 8 * rc)
        e = {"colours": cc, "format": fmt, "palette": pof16 * 16, "texels": tof16 * 16,
             "rects": rects, "at": a}
        ents.append(e)
        if fmt not in FORMATS:
            p.fail.append("entry %d format selector %d" % (i, fmt))
            continue
        nb = texel_bytes(fmt, rects)
        if nb != texel_bytes_fx(fmt, rects):
            p.fail.append("entry %d texel byte count differs between readers" % i)
        if any(w <= 0 or h <= 0 for _, _, w, h in rects):
            p.fail.append("entry %d has an empty rectangle" % i)
        e["bytes"] = nb
        if e["texels"] + nb > ts:
            p.fail.append("entry %d texels 0x%x+0x%x past the block" % (i, e["texels"], nb))
        if e["palette"] + 2 * cc > ps:
            p.fail.append("entry %d palette 0x%x+%d colours past the block" % (i, e["palette"], cc))
        for j in range(e["texels"], min(ts, e["texels"] + nb)):
            tex_used[j] = 1
        for j in range(e["palette"], min(ps, e["palette"] + 2 * cc)):
            pal_used[j] = 1
    p.info["ents"] = ents
    p.info["texel_bytes_unused"] = ts - sum(tex_used)
    p.info["palette_bytes_unused"] = ps - sum(pal_used)
    # Alignment padding between the table and the first entry.
    if ents:
        first = min(e["at"] for e in ents)
        gap = range(eo + 2 * ec, first)
        if first != (eo + 2 * ec + 3) & ~3:
            p.fail.append("first entry at 0x%x, not after the table" % first)
        for j, e in enumerate(sorted(ents, key=lambda x: x["at"])[1:]):
            prev = sorted(ents, key=lambda x: x["at"])[j]
            if e["at"] != prev["at"] + 8 + 8 * len(prev["rects"]):
                p.fail.append("entry at 0x%x does not follow the one before" % e["at"])
        last = max(ents, key=lambda x: x["at"])
        if last["at"] + 8 + 8 * len(last["rects"]) != len(data):
            p.fail.append("data after the last entry")
        if all(p.cover[j] == 0 for j in gap):
            p.info["pad_nonzero"] = sum(1 for j in gap if data[j])
            for j in gap:
                p.cover[j] = 3
    return p


# ------------------------------------------------------------ commands


def open_fs():
    return ffta2fs.open_rom()


def load_named(fs):
    files, langs = named_files(fs)
    out = []
    for path, kind, loader, pair, src in files:
        out.append((path, kind, loader, pair, fs.pc.resolve(path), src))
    return out, langs


def parse_named(fs, entry):
    path, kind, loader, pair, ref, src = entry
    if ref is None:
        return None
    data = fs.pc.entry_bytes(ref)
    if kind == "obn":
        return parse_obn(data)
    pref = fs.pc.resolve(pair)
    count = None
    if pref is not None:
        count = parse_obn(fs.pc.entry_bytes(pref)).info.get("entries")
    return parse_ebn(data, count)


def summary(p):
    i = p.info
    if p.kind == "ebn":
        return "records %d, array 0x%x, duration %g" % (i.get("records", 0), i.get("array", 0), i.get("duration", 0))
    return "texels 0x%x+0x%x, palette 0x%x+0x%x, %d entries at 0x%x" % (
        i.get("texel_offset", 0), i.get("texel_size", 0), i.get("palette_offset", 0),
        i.get("palette_size", 0), i.get("entries", 0), i.get("table", 0))


def cmd_list(args):
    fs = open_fs()
    named, _ = load_named(fs)
    for e in named:
        p = parse_named(fs, e)
        if p is None:
            print("%-44s no file" % e[0])
            continue
        extra = "  with %s" % e[3] if e[1] == "ebn" else ""
        print("%-44s %-7s %6d  %s%s" % (e[0], e[4].id, len(p.data), summary(p), extra))
    return 0


def cmd_info(args):
    if len(args) != 1:
        print("usage: ffta2obn.py info PATH|ID")
        return 2
    fs = open_fs()
    named, _ = load_named(fs)
    key = args[0]
    hit = [e for e in named if e[0] == key or (e[4] is not None and e[4].id == key)]
    if hit:
        p = parse_named(fs, hit[0])
        print("%s  ref %s  loaded by %s" % (hit[0][0], hit[0][4].id, hit[0][2]))
        if hit[0][1] == "ebn":
            print("paired with %s (%s)" % (hit[0][3], hit[0][5]))
    else:
        try:
            ref = fs.pc.ref(key) if re.match(r"^\d+(\.\d+)?$", key) else fs.pc.resolve(key)
        except KeyError:
            ref = None
        if ref is None:
            print("no such file")
            return 1
        data = fs.pc.entry_bytes(ref)
        p = parse_obn(data) if data[:2] == b"\x01\x00" else parse_ebn(data)
        print("%s  ref %s  (not a named file; parsed as %s)" % (key, ref.id, p.kind))
    print("size %d  %s" % (len(p.data), summary(p)))
    if p.kind == "ebn":
        print("+0x8 name field: %r" % p.info.get("embedded_name", ""))
        print("rec  w0        entry     child sibl  nextk vari  vid  time")
        for i, r in enumerate(p.info.get("recs", [])):
            print("%3d  %08x  %8x  %5x %5x %5x %5x %4d  %g" % (
                i, r["w0"], r["entry"], r["child"], r["sibling"], r["next_keyframe"],
                r["variant"], r["variant_id"], r["time"]))
    else:
        print("ent  colours fmt palette texels  bytes  rects")
        for i, e in enumerate(p.info.get("ents", [])):
            print("%3d  %7d %3d  0x%04x  0x%05x %6s  %d" % (
                i, e["colours"], e["format"], e["palette"], e["texels"], e.get("bytes", "?"), len(e["rects"])))
    for f in p.fail:
        print("FAIL " + f)
    return 1 if p.fail else 0


def cmd_check(args):
    fs = open_fs()
    named, langs = load_named(fs)
    fails = 0
    tot = Counter()
    bits = Counter()
    inv = Counter()
    vals = Counter()
    seen_refs = set()
    print("language codes: %s" % " ".join(langs))
    for e in named:
        p = parse_named(fs, e)
        if p is None:
            print("FAIL %s: no file" % e[0])
            fails += 1
            continue
        seen_refs.add(e[4].id)
        tot[e[1]] += 1
        r1, r2, r3, r0 = p.counts()
        tot[e[1] + "_read"] += r1
        tot[e[1] + "_unread"] += r2
        tot[e[1] + "_pad"] += r3
        tot[e[1] + "_unaccounted"] += r0
        if p.kind == "ebn":
            tot["records"] += p.info.get("records", 0)
            tot["unreachable"] += p.info.get("unreachable", 0)
            for ri, r in enumerate(p.info.get("recs", [])):
                vals["mode %d" % (r["w0"] >> 5 & 15)] += 1
                vals["align %d" % (r["w0"] >> 14 & 3)] += 1
                vals["bit 23"] += r["w0"] >> 23 & 1
                vals["bit 24"] += r["w0"] >> 24 & 1
                vals["bit 26"] += r["w0"] >> 26 & 1
                vals["no entry"] += r["entry"] == NONE32
                vals["variant id %d" % r["variant_id"]] += 1
                vals["+0x1a nonzero"] += u16(p.data, p.info["array"] + ri * REC + 0x1a) != 0
            bits.update(p.info.get("unread_bits", {}))
            inv.update(p.info.get("backlink_inverse", {}))
            if p.info.get("embedded_name", "") != e[3].rsplit("/", 1)[1]:
                tot["name_differs"] += 1
        else:
            tot["entries"] += p.info.get("entries", 0)
            tot["texel_unused"] += p.info.get("texel_bytes_unused", 0)
            tot["palette_unused"] += p.info.get("palette_bytes_unused", 0)
            tot["pad_nonzero"] += p.info.get("pad_nonzero", 0)
            for x in p.info.get("ents", []):
                vals["selector %d" % x["format"]] += 1
        for f in p.fail:
            print("FAIL %s: %s" % (e[0], f))
        fails += len(p.fail)
    distinct = len(set(fs.pc.entry_bytes(fs.pc.ref(r)) for r in seen_refs))
    print("named: %d files (%d ebn, %d obn), %d distinct refs, %d distinct contents"
          % (tot["ebn"] + tot["obn"], tot["ebn"], tot["obn"], len(seen_refs), distinct))
    print("ebn: %d records, %d unreachable from record 0, %d whose +0x8 name is not the paired obn"
          % (tot["records"], tot["unreachable"], tot["name_differs"]))
    print("ebn bytes: %d in fields with a reader, %d in fields without, %d unaccounted"
          % (tot["ebn_read"], tot["ebn_unread"], tot["ebn_unaccounted"]))
    print("ebn word-0 bits set without a reader: %s"
          % (", ".join("bit %d x%d" % (b, bits[b]) for b in sorted(bits)) or "none"))
    print("ebn +0x2e/+0x32/+0x36/+0x3a equal to the inverse of the link before them: %d of %d"
          % (inv[True], inv[True] + inv[False]))
    print("obn: %d entries; bytes: %d in fields with a reader, %d alignment padding (%d nonzero), "
          "%d unaccounted" % (tot["entries"], tot["obn_read"], tot["obn_pad"], tot["pad_nonzero"],
                              tot["obn_unaccounted"]))
    print("obn: %d texel bytes and %d palette bytes no entry covers"
          % (tot["texel_unused"], tot["palette_unused"]))
    print("values over the named files: %s" % ", ".join("%s x%d" % (k, vals[k]) for k in sorted(vals)))
    # Every other pc.bin entry and every pak entry with the same layout.
    un = Counter()
    for r in fs.pc.entries():
        if r.id in seen_refs:
            continue
        d = fs.pc.entry_bytes(r)
        k = layout_kind(d)
        if k:
            un["pc_" + k] += 1
    for ip, pp in fs.paks():
        pk = fs.pak(ip, pp)
        for i in range(pk.count()):
            try:
                d = pk.read(i)
            except Exception:
                continue
            un["pak_entries"] += 1
            k = layout_kind(d)
            if k:
                un["pak_" + k] += 1
    print("unnamed pc.bin entries with the layout and no failure: %d ebn, %d obn"
          % (un["pc_ebn"], un["pc_obn"]))
    print("unnamed pak entries (of %d) with the layout and no failure: %d ebn, %d obn"
          % (un["pak_entries"], un["pak_ebn"], un["pak_obn"]))
    print("failures: %d" % fails)
    return 1 if fails else 0


def layout_kind(d):
    """'ebn' or 'obn' when D parses with no failure under the strict
    header tests (record array at 0x20, texels at 0x10, blocks
    back to back), else None."""
    if len(d) >= 0x20 and u16(d, 2) == 2 and (len(d) - 0x20) % REC == 0 and \
            u16(d, 0) == (len(d) - 0x20) // REC and u16(d, 0):
        if not parse_ebn(d).fail:
            return "ebn"
    if len(d) >= 0x18 and u16(d, 0) == 1 and u16(d, 4) == 1 + u16(d, 2) and \
            u32(d, 8) == (u16(d, 4) + u16(d, 6)) * 16 and u32(d, 12):
        p = parse_obn(d)
        if not p.fail and p.counts()[3] == 0:
            return "obn"
    return None


# ------------------------------------------------------------ images


def entry_image(data, p, e):
    """(w, h, rgba, x0, y0) of entry E of parsed .obn P: the rectangles
    composited at their x, y; x0, y0 is the top-left in entry coordinates."""
    import ffta2png
    import ffta2sprite
    hw, zero, num, den = FORMATS[e["format"]]
    ncol = e["colours"] or {1: 32, 2: 4, 3: 16, 4: 256, 6: 8}[hw]
    pal = ffta2png.palette(data, p.info["palette_offset"] + e["palette"], ncol)
    rects = e["rects"]
    x0, y0 = min(r[0] for r in rects), min(r[1] for r in rects)
    w = max(r[0] + r[2] for r in rects) - x0
    h = max(r[1] + r[3] for r in rects) - y0
    out = bytearray(4 * w * h)
    t = p.info["texel_offset"] + e["texels"]
    bits = 8 * num // den
    for rx, ry, rw, rh in rects:
        n = rw * rh
        raw = data[t:t + n * num // den]
        t += n * num // den
        for k in range(n):
            if bits == 8:
                px = ffta2sprite.texel_rgba(raw[k], hw, pal, zero) if hw != 4 else \
                    ffta2sprite.texel_rgba(raw[k], 4, pal, zero)
            else:
                per = 8 // bits
                i = (raw[k // per] >> (bits * (k % per))) & ((1 << bits) - 1)
                r, g, b = pal[i] if i < len(pal) else (255, 0, 255)
                px = bytes((r, g, b, 0 if (zero and i == 0) else 255))
            o = 4 * ((ry - y0 + k // rw) * w + (rx - x0 + k % rw))
            out[o:o + 4] = px
    return w, h, bytes(out), x0, y0


def write_pngs(fs, put):
    """PNG per entry of every named .obn: PUT(rel_path, bytes). Returns the
    paths PUT returned. Files with the same contents are written once."""
    import ffta2png
    outs, seen = [], set()
    files, _ = load_named(fs)
    for path, kind, loader, pair, ref, src in files:
        if kind != "obn" or ref is None:
            continue
        data = fs.pc.entry_bytes(ref)
        if data in seen:
            continue
        seen.add(data)
        p = parse_obn(data)
        if p.fail:
            continue
        stem = os.path.splitext(path)[0]
        for i, e in enumerate(p.info["ents"]):
            if e["format"] not in FORMATS or not e["rects"]:
                continue
            w, h, rgba, _, _ = entry_image(data, p, e)
            outs.append(put("%s/%03d.png" % (stem, i), ffta2png.png_rgba(w, h, rgba)))
    return outs


def cmd_png(args):
    out = args[0] if args else os.path.join(ROOT, "build", "obn")
    fs = open_fs()

    def put(rel, data):
        dst = os.path.join(out, rel)
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        with open(dst, "wb") as f:
            f.write(data)
        return dst
    n = len(write_pngs(fs, put))
    print("%d PNGs under %s" % (n, out))
    return 0


def main(argv):
    cmds = {"list": cmd_list, "info": cmd_info, "check": cmd_check, "png": cmd_png}
    if not argv or argv[0] not in cmds:
        print(__doc__)
        return 0 if not argv or argv[0] in ("-h", "--help") else 2
    return cmds[argv[0]](argv[1:])


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
