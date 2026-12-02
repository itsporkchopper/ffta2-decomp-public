#!/usr/bin/env python3
"""Expected sizes and SHA-1s for the C ROM reader (port/ui/romfs.c), from
tools/ffta2fs.py. port/tests/romfs_test.sh runs it.

    python3 tools/native/romfs_oracle.py ROM OUT.tsv

One row per file: PATH <TAB> SIZE <TAB> SHA1, or PATH <TAB> - <TAB> - when
the reader must return NULL. PATH forms:

  nitro:P             NitroFS file P (romfs_file and romfs_read)
  pc:P                pc.idx/pc.bin file P (romfs_read)
  pak:IDX|PAK|N       entry N of an idx/pak pair (romfs_pak_entry)
  lz8:IDX|PAK|N       that entry decoded with uncompress_lz8 (romfs_lz8)

Rows: every NitroFS file, the four menu/font files, every menu/dst_bin
texture ffta2sprite names, face.pak entries 0-9, UnitCg.pak entries 0-9
(LZ8 streams the sprite loaders decode themselves) and paths with no file.
Output holds no game bytes, only hashes; it goes under build/.
"""

import hashlib
import os
import sys

TOOLS = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, TOOLS)
import ffta2fs  # noqa: E402
import ffta2font  # noqa: E402
import ffta2sprite  # noqa: E402

UNITCG = ("char/rom/rom_idx/UnitCg.rom_idx", "char/rom/pak/UnitCg.pak")


def row(path, data):
    if data is None:
        return "%s\t-\t-\n" % path
    return "%s\t%d\t%s\n" % (path, len(data), hashlib.sha1(data).hexdigest())


def dst_paths(fs):
    local = ffta2sprite.dst_local_names(fs)
    out = [ffta2sprite.DST_LOCAL_FMT % (lang, n) for n in local for lang in ffta2sprite.LANGS]
    shared = sorted(set(n for _, n in ffta2sprite.code_texture_names(fs) if n not in local))
    out += [ffta2sprite.DST_SHARED_FMT % n for n in shared]
    return [p for p in out if fs.pc.resolve(p) is not None]


def pak_rows(fs, idx, pak, count, lz8=False):
    p = fs.pak(idx, pak)
    out = []
    for i in range(min(count, p.count())):
        try:
            data = p.read(i)
        except ffta2fs.FormatError:
            data = None
        key = "%s|%s|%d" % (idx, pak, i)
        if lz8:
            out.append(row("lz8:" + key, None if data is None else ffta2fs.uncompress_lz8(data)[0]))
        else:
            out.append(row("pak:" + key, data))
    return out


def missing_paths(fs):
    """Paths that resolve to nothing: one in an empty bucket and one in a
    list bucket whose sub-entries all reject it."""
    empty = lst = None
    for i in range(100000):
        p = "port/none/%d.bin" % i
        b = fs.pc.buckets[ffta2fs.hash_path(p, fs.pc.hash_size)]
        if empty is None and b.kind == "empty":
            empty = p
        if lst is None and b.kind == "list" and fs.pc.resolve(p) is None:
            lst = p
        if empty and lst:
            break
    return [p for p in (empty, lst) if p]


def main(argv):
    if len(argv) != 3:
        sys.stderr.write(__doc__)
        return 2
    with open(argv[1], "rb") as f:
        fs = ffta2fs.GameFS(f.read())
    rows = []
    for path in sorted(fs.rom.files):
        rows.append(row("nitro:" + path, fs.rom.read(path)))
    rows.append(row("nitro:master/none.bin", None))
    pc = [ffta2font.IMAGE_PATH, ffta2font.TABLE_PATH, ffta2font.WIDTH_PATH, ffta2font.PALETTE_PATH]
    pc += dst_paths(fs)
    for path in pc:
        rows.append(row("pc:" + path, fs.read(path)))
    for path in missing_paths(fs):
        rows.append(row("pc:" + path, None))
    rows += pak_rows(fs, ffta2sprite.FACE_IDX, ffta2sprite.FACE_PAK, 10)
    rows += pak_rows(fs, UNITCG[0], UNITCG[1], 10, lz8=True)
    rows.append(row("pak:%s|%s|%d" % (ffta2sprite.FACE_IDX, ffta2sprite.FACE_PAK, 100000), None))
    d = os.path.dirname(argv[2])
    if d and not os.path.isdir(d):
        os.makedirs(d)
    with open(argv[2], "w") as f:
        f.writelines(rows)
    print("%s: %d rows" % (argv[2], len(rows)))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
