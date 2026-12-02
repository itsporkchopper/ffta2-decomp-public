#!/usr/bin/env python3
"""FFTA2 streamed music (strm/bgmNN.bin): header parser, IMA-ADPCM decoder
and WAV writer, following the matched AudioStream_* code. Layout and
evidence: docs/formats/audio.md.

  python3 tools/ffta2audio.py info [--rom ROM]
  python3 tools/ffta2audio.py wav  [--rom ROM] OUTDIR
  python3 tools/ffta2audio.py crosscheck [--rom ROM]   # vs the matched C, needs clang

Library: parse_stream(data) -> Stream; decode(stream, steps, deltas) ->
(right, left) sample lists; to_wav(stream, right, left) -> bytes;
rom_tables(fs) -> (step table, index table) read from the ROM's ARM9.
"""

import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ffta2fs  # noqa: E402

STEP_TABLE_ADDR = 0x0211968C   # gAudioStreamImaStepTable, 89 s32
INDEX_TABLE_ADDR = 0x0211964C  # gAudioStreamImaIndexTable, 16 s32
ARM9_BASE = 0x02000000
IMA_TAG = 0x20414D49           # "IMA " (AudioStreamRuntime.c:387)
CHUNK = 0x400                  # AudioStreamRuntime.c:388
SND_TIMER_CLOCK = 0xFFB0FF     # AudioStreamRuntime.c:504


class Stream(object):
    pass


def parse_stream(data):
    """AudioStream_ReadHeader (src/main/AudioStreamRuntime.c:372-417)."""
    if len(data) < 0x1C:
        raise ffta2fs.FormatError("stream shorter than its header")
    s = Stream()
    s.tag0, s.total, s.codec, s.rate = struct.unpack_from("<4I", data, 0)
    s.loop_start_id, s.loop_end_id = struct.unpack_from("<HH", data, 0x10)
    s.pad = data[0x14:0x18]
    s.kind = struct.unpack_from("<b", data, 0x18)[0]   # AudioStreamRuntime.c:21, :175
    s.marker_count = struct.unpack_from("<h", data, 0x1A)[0]
    s.markers = []
    for i in range(s.marker_count):
        mid, x, w = struct.unpack_from("<HHI", data, 0x1C + 8 * i)
        s.markers.append((mid, x, w))
    s.data_offset = 0x1C + 8 * s.marker_count             # AudioStreamRuntime.c:165
    s.data_size = (s.total - 0x10) - 0x14 - ((s.marker_count - 1) << 3)  # AudioStreamRuntime.c:384-386
    if s.data_offset + s.data_size > len(data):
        raise ffta2fs.FormatError("stream data runs past the file")
    s.loop_start, s.loop_end = 0, 0x7FFFFFFE             # AudioStreamRuntime.c:409-410
    for mid, _, w in s.markers:
        v = ((w << 1) & 0xFFFFFFFF & ~0x80000001) // 2   # AudioStreamRuntime.c:396, :412, :415
        if mid == s.loop_start_id:
            s.loop_start = v
        if mid == s.loop_end_id:
            s.loop_end = v
    s.data = data[s.data_offset:s.data_offset + s.data_size]
    return s


def rom_tables(fs):
    a9 = fs.rom.arm9()
    o = STEP_TABLE_ADDR - ARM9_BASE
    steps = list(struct.unpack_from("<89i", a9, o))
    o = INDEX_TABLE_ADDR - ARM9_BASE
    deltas = list(struct.unpack_from("<16i", a9, o))
    return steps, deltas


def _tables(steps, deltas):
    """(delta, next index) for every (step index, nibble), the
    data-independent part of DecodeImaSamples.c:52-73."""
    out = []
    for i in range(len(steps)):
        row = []
        step = steps[i]
        for nib in range(16):
            j = i + deltas[nib]
            j = 0 if j < 0 else (len(steps) - 1 if j > len(steps) - 1 else j)
            d = step >> 3
            if nib & 4:
                d += step
            if nib & 2:
                d += step >> 1
            if nib & 1:
                d += step >> 2
            row.append((-d if nib & 8 else d, j))
        out.append(row)
    return out


def decode_block(src, state, table):
    """AudioStream_DecodeImaSamples (src/main/AudioStream_DecodeImaSamples.c:25-86)
    for every nibble of SRC, high nibble first (.c:28-30). STATE is
    [predictor (x256), step index]; returns the s16 samples."""
    pred, idx = state
    out = []
    app = out.append
    for b in src:
        for nib in (b >> 4, b & 15):
            d, idx = table[idx][nib]
            pred += d
            if pred < -0x800000:
                pred = -0x800000
            elif pred > 0x7FFF00:
                pred = 0x7FFF00
            v = pred + 0x80
            app(-((-v) >> 8) if v < 0 else v >> 8)
    state[0], state[1] = pred, idx
    return out


def decode(s, steps, deltas):
    """The data as AudioStream_ReadDecodeChunk + DecodeStereoImaChunk
    decode it: each 0x100-byte block is 0x80 bytes for the channel played
    on the right (decoder 0) then 0x80 for the left (decoder 1), states
    starting at 0 (AudioStreamRuntime.c:95-98). Only whole blocks
    are decoded (the game decodes stale buffer bytes after a short last
    read). Returns (right, left, leftover bytes)."""
    table = _tables(steps, deltas)
    st0, st1 = [0, 0], [0, 0]
    right, left = [], []
    data = s.data
    n = len(data) // 0x100
    for k in range(n):
        o = k * 0x100
        right.extend(decode_block(data[o:o + 0x80], st0, table))
        left.extend(decode_block(data[o + 0x80:o + 0x100], st1, table))
    return right, left, len(data) - n * 0x100


def to_wav(s, right, left):
    """16-bit stereo WAV at the stream's rate; for kind 1 streams with
    loop markers, a smpl chunk with the loop (end inclusive = end - 1)."""
    n = min(len(left), len(right))
    pcm = bytearray(4 * n)
    struct.pack_into("<%dh" % (2 * n), pcm, 0, *[v for pair in zip(left, right) for v in pair])
    fmt = struct.pack("<HHIIHH", 1, 2, s.rate, s.rate * 4, 4, 16)
    chunks = b"fmt " + struct.pack("<I", len(fmt)) + fmt
    if s.kind == 1 and s.loop_end <= n and s.loop_start < s.loop_end:
        smpl = struct.pack("<9I", 0, 0, 1000000000 // s.rate if s.rate else 0, 60, 0, 0, 0, 1, 0)
        smpl += struct.pack("<6I", 0, 0, s.loop_start, s.loop_end - 1, 0, 0)
        chunks += b"smpl" + struct.pack("<I", len(smpl)) + smpl
    chunks += b"data" + struct.pack("<I", len(pcm)) + bytes(pcm)
    return b"RIFF" + struct.pack("<I", 4 + len(chunks)) + b"WAVE" + chunks


def streams(fs):
    return sorted(p for p in fs.rom.files if p.startswith("strm/"))


def describe(s):
    return ("rate %d Hz, kind %d, %d markers, data 0x%x bytes at 0x%x, loop %d-%d"
            % (s.rate, s.kind, s.marker_count, s.data_size, s.data_offset, s.loop_start, s.loop_end))


_DRIVER = r"""
#include <stdio.h>
#include <stdlib.h>
typedef unsigned char u8; typedef short s16; typedef int s32;
void AudioStream_DecodeImaSamples(u8 *c, s16 *o, s32 n, s32 *st);
int main(int argc, char **argv) {
    FILE *f = fopen(argv[1], "rb"); long n, k, b; u8 *d; s16 *r, *l;
    s32 st0[2] = {0, 0}, st1[2] = {0, 0};
    fseek(f, 0, 2); n = ftell(f); rewind(f); d = malloc(n); fread(d, 1, n, f); fclose(f);
    b = n / 0x100; r = malloc(b * 512); l = malloc(b * 512);
    for (k = 0; k < b; k++) {
        AudioStream_DecodeImaSamples(d + k * 0x100, r + k * 256, 256, st0);
        AudioStream_DecodeImaSamples(d + k * 0x100 + 0x80, l + k * 256, 256, st1);
    }
    f = fopen(argv[2], "wb"); fwrite(r, 2, b * 256, f); fwrite(l, 2, b * 256, f); fclose(f);
    return 0;
}
"""


def crosscheck(fs, steps, deltas, workdir):
    """Compile src/main/AudioStream_DecodeImaSamples.c for the host with
    the ROM's tables and compare its output with decode() on every
    stream. Returns the number of streams that differ."""
    import subprocess
    if not os.path.isdir(workdir):
        os.makedirs(workdir)
    with open(os.path.join(workdir, "drv.c"), "w") as f:
        f.write(_DRIVER)
    src = os.path.join(ffta2fs.ROOT, "src", "main", "AudioStream_DecodeImaSamples.c")
    with open(src) as f:
        text = f.read()
    # The source may define the tables (they moved into C) or only declare
    # them; supply the ROM's copy only for the ones it does not define.
    with open(os.path.join(workdir, "tables.c"), "w") as f:
        for name, values in (("gAudioStreamImaStepTable", steps),
                             ("gAudioStreamImaIndexTable", deltas)):
            if not re.search(r"\b%s\s*\[[^\]]*\]\s*=" % name, text):
                f.write("const int %s[] = {%s};\n" % (name, ",".join(map(str, values))))
    exe = os.path.join(workdir, "drv")
    subprocess.check_call(["clang", "-w", "-O1", "-include", "stdint.h",
                           "-I", os.path.join(ffta2fs.ROOT, "include"), "-o", exe,
                           os.path.join(workdir, "drv.c"), os.path.join(workdir, "tables.c"),
                           src])
    bad = 0
    for path in streams(fs):
        s = parse_stream(fs.rom.read(path))
        raw, pcm = os.path.join(workdir, "in.raw"), os.path.join(workdir, "out.pcm")
        with open(raw, "wb") as f:
            f.write(s.data)
        subprocess.check_call([exe, raw, pcm])
        right, left, _ = decode(s, steps, deltas)
        mine = struct.pack("<%dh" % len(right), *right) + struct.pack("<%dh" % len(left), *left)
        with open(pcm, "rb") as f:
            same = f.read() == mine
        bad += not same
        print("%s: %s" % (path, "identical" if same else "DIFFERS"))
    return bad


def main(argv=None):
    import argparse
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--rom", default=None)
    sub = ap.add_subparsers(dest="cmd")
    sub.add_parser("info")
    p = sub.add_parser("wav")
    p.add_argument("outdir")
    sub.add_parser("crosscheck")
    a = ap.parse_args(argv)
    if not a.cmd:
        ap.print_help()
        return 2
    fs = ffta2fs.open_rom(a.rom)
    steps, deltas = rom_tables(fs)
    if a.cmd == "crosscheck":
        # A private directory per run: build/ is shared by every worktree, so a
        # fixed path lets two concurrent crosschecks overwrite each other's files.
        import shutil
        import tempfile
        workdir = tempfile.mkdtemp(prefix="ffta2audio-")
        try:
            return 1 if crosscheck(fs, steps, deltas, workdir) else 0
        finally:
            shutil.rmtree(workdir, ignore_errors=True)
    bad = 0
    for path in streams(fs):
        try:
            s = parse_stream(fs.rom.read(path))
        except ffta2fs.FormatError as e:
            print("%s: FAIL %s" % (path, e))
            bad += 1
            continue
        if a.cmd == "info":
            print("%s: %s" % (path, describe(s)))
            continue
        right, left, rest = decode(s, steps, deltas)
        out = os.path.join(a.outdir, os.path.basename(path)[:-4] + ".wav")
        if not os.path.isdir(a.outdir):
            os.makedirs(a.outdir)
        with open(out, "wb") as f:
            f.write(to_wav(s, right, left))
        print("%s: %d samples, %d bytes left over -> %s" % (path, len(left), rest, out))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
