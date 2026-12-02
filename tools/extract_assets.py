#!/usr/bin/env python3
"""Extract FFTA2 (USA) assets from a ROM the user supplies.

  python3 tools/extract_assets.py ROM [OUTDIR]     (OUTDIR default build/assets)

Refuses any ROM whose SHA-1 is not the USA release's. Writes:

  nitro/<path>              NitroFS files other than pc.bin/pc.idx, as stored
  pc/<id>.bin               every pc.bin file as stored (id "S" or "S.J",
                            docs/formats/archive.md)
  pak/<pak path>/<NNNN>.bin every readable entry of every idx/pak pair
  lz8/<source>.bin          content found to be LZ8, decompressed
  text/<pak path>/<NNNN>.txt  message tables as UTF-8 (docs/formats/text.md)
  maps/                     battle maps: parsed JSON, texture and map PNGs
  obn/                      .obn display images, one PNG per entry
                            (docs/formats/map.md)
  audio/bgmNN.wav           streamed music (docs/formats/audio.md)
  sprites/{unit,atl,face}/NNN.png, sprites/dst/LANG/NAME.png, font/glyphs.png
                            previews (docs/formats/sprites.md, font.md)
  efx/<id>/tex_NNN_C.png    effect textures (docs/formats/efx.md)
  manifest.json             per file: source, offsets, sizes, compression,
                            detected format, output paths

Idempotent: a file is rewritten only when its bytes change, and the
manifest is deterministic.
"""

import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ffta2fs  # noqa: E402
import ffta2audio  # noqa: E402
import ffta2efx  # noqa: E402
import ffta2font  # noqa: E402
import ffta2sprite  # noqa: E402

try:
    import ffta2text  # noqa: E402
except ImportError:  # pragma: no cover
    ffta2text = None


MAGICS = [
    (b"SDAT", "sdat"), (b"EFX0", "efx"), (b"DSL\0", "dsl"), (b"RIFF", "riff"),
    (b"BMD0", "nsbmd"), (b"BTX0", "nsbtx"), (b"BCA0", "nsbca"), (b"NCGR", "ncgr"),
    (b"RLCN", "nclr"), (b"RGCN", "ncgr"), (b"RCSN", "nscr"),
]


def detect(data):
    for m, name in MAGICS:
        if data.startswith(m):
            return name
    if ffta2fs.looks_lz8(data):
        return "lz8"
    return "unknown"


class Writer(object):
    def __init__(self, root):
        self.root = root
        self.written = 0
        self.kept = 0

    def put(self, rel, data):
        path = os.path.join(self.root, rel)
        d = os.path.dirname(path)
        if not os.path.isdir(d):
            os.makedirs(d)
        if os.path.exists(path) and os.path.getsize(path) == len(data):
            with open(path, "rb") as f:
                if f.read() == data:
                    self.kept += 1
                    return rel
        with open(path, "wb") as f:
            f.write(data)
        self.written += 1
        return rel


def safe(path):
    return path.replace("\\", "/").lstrip("/").replace("..", "__")


def extract(rom_path, outdir, log=sys.stdout):
    with open(rom_path, "rb") as f:
        data = f.read()
    digest = ffta2fs.sha1(data)
    if digest != ffta2fs.USA_SHA1:
        raise SystemExit("%s: SHA-1 %s is not Final Fantasy Tactics A2 (USA), %s; "
                         "refusing to extract" % (rom_path, digest, ffta2fs.USA_SHA1))
    fs = ffta2fs.GameFS(data)
    w = Writer(outdir)
    man = {"rom_sha1": digest, "nitro": [], "pc": [], "paks": [], "text": [], "audio": []}
    fails = []

    for path in sorted(fs.rom.files):
        if path in (ffta2fs.PC_BIN, ffta2fs.PC_IDX):
            continue
        off, size = fs.rom.file_range(path)
        out = w.put(os.path.join("nitro", safe(path)), fs.rom.read(path))
        man["nitro"].append({"path": path, "rom_offset": off, "size": size, "out": out})

    names = fs.names()
    for r in fs.pc.entries():
        raw = fs.pc.entry_bytes(r)
        fmt = detect(raw)
        ent = {"id": r.id, "slot": r.slot, "sub": r.sub, "offset": r.offset, "size": r.size,
               "keys": [[chr(c), p] for c, p in r.keys], "compression": "none",
               "format": fmt, "candidate_names": [p for p, _ in names.get(r.id, [])],
               "out": w.put(os.path.join("pc", r.id + ".bin"), raw)}
        if fmt == "lz8":
            ent["lz8_out"] = w.put(os.path.join("lz8", "pc", r.id + ".bin"), ffta2fs.uncompress_lz8(raw)[0])
        man["pc"].append(ent)

    for ip, pp in fs.paks():
        pak = fs.pak(ip, pp)
        pe = {"idx": ip, "pak": pp, "idx_id": fs.pc.resolve(ip).id, "pak_id": pak.ref.id,
              "scratch": pak.index.scratch, "entries": []}
        for c in range(pak.count()):
            e = pak.entry(c)
            row = {"index": c, "type": e.type, "compression": ffta2fs.TYPE_NAMES[e.type],
                   "offset": e.offset, "size": e.size, "stored": e.stored,
                   "exact_size": e.record.exact_size if e.type == 0 else None}
            if e.type >= 5:
                row["format"] = "no-file"
            else:
                try:
                    b = pak.read(c)
                except ffta2fs.FormatError as ex:
                    fails.append("%s %d: %s" % (pp, c, ex))
                    row["error"] = str(ex)
                    pe["entries"].append(row)
                    continue
                row["format"] = detect(b) if b else "empty"
                row["out"] = w.put(os.path.join("pak", safe(pp), "%04d.bin" % c), b)
                if row["format"] == "lz8":
                    row["lz8_out"] = w.put(os.path.join("lz8", "pak", safe(pp), "%04d.bin" % c),
                                           ffta2fs.uncompress_lz8(b)[0])
            pe["entries"].append(row)
        man["paks"].append(pe)

    if ffta2text is not None:
        for item in ffta2text.extract_all(fs):
            rel = w.put(os.path.join("text", safe(item["pak"]), "%04d.txt" % item["index"]),
                        item["text"].encode("utf-8"))
            meta = dict((k, v) for k, v in item.items() if k != "text")
            meta["out"] = rel
            man["text"].append(meta)

    import ffta2map  # docs/formats/map.md
    man["maps"] = []
    try:
        maps = ffta2map.Maps(fs)
    except Exception as ex:  # a ROM without the map files
        maps = None
        fails.append("maps: %s" % ex)
    for i in range(maps.count() if maps else 0):
        try:
            outs = [w.put(os.path.join("maps", rel), data) for rel, data in ffta2map.render(maps, i)]
        except Exception as ex:
            fails.append("map %d: %s" % (i, ex))
            continue
        man["maps"].append({"record": i, "out": outs})

    steps, deltas = ffta2audio.rom_tables(fs)
    for path in ffta2audio.streams(fs):
        try:
            s = ffta2audio.parse_stream(fs.rom.read(path))
            right, left, rest = ffta2audio.decode(s, steps, deltas)
        except ffta2fs.FormatError as ex:
            fails.append("%s: %s" % (path, ex))
            continue
        rel = w.put(os.path.join("audio", os.path.basename(path)[:-4] + ".wav"),
                    ffta2audio.to_wav(s, right, left))
        man["audio"].append({"path": path, "rate": s.rate, "kind": s.kind,
                             "loop_start": s.loop_start, "loop_end": s.loop_end,
                             "samples": len(left), "out": rel})

    try:
        man["sprites"] = ffta2sprite.write_pngs(
            fs, None, ["unit", "atl", "face", "dst"],
            put=lambda rel, data: w.put(os.path.join("sprites", rel), data))
        man["sprites"].append(w.put(os.path.join("font", "glyphs.png"), ffta2sprite.png_rgba(
            *ffta2font.glyph_sheet(ffta2font.Font(fs)))))
        man["sprites"] += ffta2efx.write_pngs(fs, lambda rel, data: w.put(os.path.join("efx", rel), data))
    except ffta2fs.FormatError as ex:
        fails.append("sprites: %s" % ex)

    import ffta2obn  # docs/formats/ebn-obn.md
    try:
        man["obn"] = ffta2obn.write_pngs(fs, lambda rel, data: w.put(os.path.join("obn", rel), data))
    except ffta2fs.FormatError as ex:
        fails.append("obn: %s" % ex)

    man["failures"] = fails
    w.put("manifest.json", (json.dumps(man, indent=1, sort_keys=True) + "\n").encode())
    log.write("%s: %d files written, %d unchanged, %d failures\n" % (outdir, w.written, w.kept, len(fails)))
    for f in fails:
        log.write("FAIL %s\n" % f)
    return len(fails)


def main(argv=None):
    import argparse
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("rom")
    ap.add_argument("outdir", nargs="?", default=os.path.join(ffta2fs.ROOT, "build", "assets"))
    a = ap.parse_args(argv)
    return 1 if extract(a.rom, a.outdir) else 0


if __name__ == "__main__":
    sys.exit(main())
