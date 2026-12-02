#!/usr/bin/env python3
"""Minimal PNG writer and DS colour helpers (standard library only).

  png_rgba(w, h, rgba)        PNG bytes for 8-bit RGBA pixels (len 4*w*h)
  bgr555_rgb(c)               (r, g, b) 0-255 from a DS BGR555 halfword
  palette(data, offset, n)    n BGR555 colours from data at offset, as RGB

The output is deterministic (fixed zlib level, no timestamps), so a tool
that rewrites a PNG only when its bytes change stays idempotent.
"""

import struct
import zlib


def _chunk(kind, body):
    return struct.pack(">I", len(body)) + kind + body + struct.pack(">I", zlib.crc32(kind + body) & 0xFFFFFFFF)


def png_rgba(w, h, rgba):
    if w <= 0 or h <= 0 or len(rgba) != 4 * w * h:
        raise ValueError("png_rgba: %dx%d needs %d bytes, got %d" % (w, h, 4 * w * h, len(rgba)))
    stride = 4 * w
    raw = bytearray()
    for y in range(h):
        raw.append(0)  # filter type 0 (none)
        raw += rgba[y * stride:(y + 1) * stride]
    ihdr = struct.pack(">IIBBBBB", w, h, 8, 6, 0, 0, 0)
    return (b"\x89PNG\r\n\x1a\n" + _chunk(b"IHDR", ihdr) +
            _chunk(b"IDAT", zlib.compress(bytes(raw), 6)) + _chunk(b"IEND", b""))


def bgr555_rgb(c):
    r, g, b = c & 0x1F, (c >> 5) & 0x1F, (c >> 10) & 0x1F
    return ((r << 3) | (r >> 2), (g << 3) | (g >> 2), (b << 3) | (b >> 2))


def palette(data, offset, n):
    out = []
    for i in range(n):
        o = offset + 2 * i
        out.append(bgr555_rgb(struct.unpack_from("<H", data, o)[0]) if o + 2 <= len(data) else (0, 0, 0))
    return out
