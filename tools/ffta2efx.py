#!/usr/bin/env python3
"""FFTA2 effect resources (.efx): container, records and resource payloads.

Mirrors the matched parser; docs/formats/efx.md gives the field tables with
the src file:line of every read.

  file      "EFX0010\\0" (or 0009/0008), 8 more header bytes, then chunks
            (Efx_ParseResource in Efx_ParseResource.c)
  chunk     s32 length (whole chunk), u16 class, u16 type, u32 relocation base,
            body (EfxResourceChunkHeader in efx_packed_resource.h)
  types     0x800 node, 0xa00 element, 0x700 transform, 0x600/0x610/0x620
            sequence descriptor/command/entry, 0xb00 resource payload
            (Efx_ParseResourceCommand in Efx_ParseResourceCommand.c)
  payloads  0x50 sprite, 0x51 sprite sequence, 0x52 texture, 0x54 mesh,
            0x5b colour transfer, 0x5c OAM sprite, 0x5d BG3
            (Efx_ReadOrCreateResourcePayload in Efx_ReadOrCreateResourcePayload.c)

  sequences 0x600 +4: the sequence descriptor (initial, timed, completion,
            attachment and selector command indices with their ticks);
            check validates the indices against the file's 0x610 commands
            and the 0x610 chunks against the bound path's slot size.
  records   0x800 node, 0xa00 element, 0x700 transform: "u16 id, u8 kind,
            u8, record"; the record's fixed part (the chunk's offset word)
            holds curve descriptors and scalar fields per kind, the rest is
            the pool of curve tables the descriptors point at
            (*_RelocateByKind, Curve_Relocate*Tables). check validates the
            layout per kind, table spans, ids against the resource tables.

  entries   0x620 +16: the sequence-command entry; kind 1 starts a node with
            an element resource over a tick range, kind 2 holds timed
            events (0x34-byte records, opcode switch in
            EfxCommand_ExecuteTimedEvents). check validates kinds, ids
            against the tables and the file, and event order.

CLI:

  ffta2efx.py check [--rom ROM]        # every EFX file: 0 failures, byte coverage
  ffta2efx.py list  [--rom ROM]        # one line per file: id, size, chunks, candidate names
  ffta2efx.py info  [--rom ROM] ID     # chunk listing of pc.bin file ID
  ffta2efx.py records [--rom ROM] ID [--curves]   # node/element/transform records and sequence entries
  ffta2efx.py frames [--rom ROM] ID    # each sprite frame's texel rectangle and quad origin
  ffta2efx.py png   [--rom ROM] [--out DIR]   # textures (formats 6, 7) as PNG

Output contains game graphics and goes under build/ only.
"""

import os
import struct
import sys
from collections import Counter

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ffta2fs  # noqa: E402
import ffta2sprite  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUTDIR = os.path.join(ROOT, "build", "efx")

MAGICS = {b"EFX0010\0": 10, b"EFX0009\0": 9, b"EFX0008\0": 8}   # gEfxVersion{10,9,8}Magic
HEADER = 0x10            # first chunk in Efx_ParseResource
CHUNK_HEADER = 0xc

T_SEQ, T_SEQ_CMD, T_SEQ_ENTRY = 0x600, 0x610, 0x620
T_TRANSFORM, T_NODE, T_ELEMENT, T_RESOURCE = 0x700, 0x800, 0xa00, 0xb00
TYPE_NAMES = {T_SEQ: "sequence", T_SEQ_CMD: "sequence command", T_SEQ_ENTRY: "sequence entry",
              T_TRANSFORM: "transform", T_NODE: "node", T_ELEMENT: "element", T_RESOURCE: "resource"}
K_SPRITE, K_SEQUENCE, K_TEXTURE, K_MESH, K_COLOR, K_OAM, K_BG3 = 0x50, 0x51, 0x52, 0x54, 0x5b, 0x5c, 0x5d
KIND_NAMES = {K_SPRITE: "sprite", K_SEQUENCE: "sprite sequence", K_TEXTURE: "texture", K_MESH: "mesh",
              K_COLOR: "colour transfer", K_OAM: "oam sprite", K_BG3: "bg3"}

# Efx_ReadTextureResourcePayload.c:41-46 (palette bytes from the u8 code)
# and :62-73 (texel bytes from width * height).
TEX_PALETTE = {0: 6, 0x80: 6, 1: 10, 0x81: 10, 6: -1, 7: -1, 8: -1}       # shift; -1 = code << 1
TEX_TEXELS = {0: (1, 2), 1: (1, 1), 6: (1, 1), 7: (1, 1), 8: (1, 4),
              0x80: (4, 1), 0x81: (4, 1), 2: (2, 1), 3: (3, 1), 4: (4, 1)}  # (mul, div)
TEX_GX = {6: 6, 7: 1, 8: 5}                                              # :83-88


class FormatError(ffta2fs.FormatError):
    pass


def U(fmt, d, o):
    if o + struct.calcsize(fmt) > len(d):
        raise FormatError("read %s at 0x%x past 0x%x" % (fmt, o, len(d)))
    return struct.unpack_from(fmt, d, o)


class Chunk(object):
    __slots__ = ("offset", "length", "cls", "type", "body_size", "key", "kind", "payload_end", "info", "record", "entry")


def sprite_frame(d, r):
    """The 0x70-byte sprite frame record at R (docs/formats/efx.md "0x50
    sprite"): four quad vertices (s32 x, y, z, fx12 effect units:
    Efx_DrawSpriteResourceFrame.c:97-100), per vertex s32 u, v (fx12 of
    the texture size, shifted by its width / height shift: :194-202), the
    RGBA modulation (:112-113), flags and texture index (+0x6c, +0x6d)."""
    return {"vertices": [U("<iii", d, r + 16 * v) for v in range(4)],
            "uv": [U("<ii", d, r + 0x40 + 8 * v) for v in range(4)],
            "rgba": tuple(bytearray(d[r + 0x60:r + 0x64])),
            "flags": d[r + 0x6c], "texture": d[r + 0x6d]}


def frame_rect(frame, w, h):
    """The texel rectangle (x0, y0, x1, y1) a frame's UVs cover in a W x H
    texture, and the quad's origin inside it (ax, ay): the vertex (0, 0)
    point, x right and y up in effect units (Efx_DrawSpriteResourceFrame.c),
    one texel per 1/100 unit where the quad spans its texels."""
    us = [u * w // 4096 for u, v in frame["uv"]]
    vs = [v * h // 4096 for u, v in frame["uv"]]
    xs = [x for x, y, z in frame["vertices"]]
    ys = [y for x, y, z in frame["vertices"]]
    x0, x1, y0, y1 = min(us), max(us), min(vs), max(vs)
    ax = (-min(xs) * (x1 - x0) + (max(xs) - min(xs)) // 2) // (max(xs) - min(xs)) if max(xs) > min(xs) else 0
    ay = (max(ys) * (y1 - y0) + (max(ys) - min(ys)) // 2) // (max(ys) - min(ys)) if max(ys) > min(ys) else 0
    return (x0, y0, x1, y1), (ax, ay)


def payload(kind, d, p, cov):
    """Parse a resource payload at P; add spans to COV; return (end, info).
    END is where the bytes the game reads stop."""
    if kind == K_TEXTURE:                       # Efx_ReadTextureResourcePayload.c
        fmt = d[p]
        cov.add(p, p + 1, "texture format")     # :34-37
        if fmt == 0xff:
            return p + 1, {"format": fmt}
        if fmt not in TEX_TEXELS:
            raise FormatError("texture format 0x%x" % fmt)
        code = d[p + 2]                          # :38
        w, h = U("<HH", d, p + 4)                # :39-40
        cov.add(p + 1, p + 2, "unread")
        cov.add(p + 2, p + 3, "texture palette code")
        cov.add(p + 3, p + 4, "unread")
        cov.add(p + 4, p + 8, "texture size")
        cov.add(p + 8, p + 12, "texture words (stored, no reader found)")   # :41-42
        cov.add(p + 12, p + 16, "unread")
        q = p + 16                               # :43
        pal = 0
        if code:
            sh = TEX_PALETTE.get(fmt)
            if sh is None:
                raise FormatError("texture format 0x%x with a palette" % fmt)
            pal = code << 1 if sh < 0 else code << sh
            cov.add(q, q + pal, "texture palette")
            q += pal
        mul, div = TEX_TEXELS[fmt]
        n = w * h * mul // div
        cov.add(q, q + n, "texture texels")
        return q + n, {"format": fmt, "w": w, "h": h, "palette": (q - pal, pal), "texels": (q, n)}
    if kind == K_SPRITE:                         # Efx_ReadSpriteResourcePayload.c
        n, tc, b3, logical = U("<HBBI", d, p)    # :13-16
        cov.add(p, p + 2, "sprite record count")
        cov.add(p + 2, p + 3, "sprite texture count")
        cov.add(p + 3, p + 4, "sprite byte 3 (stored, no reader found)")
        cov.add(p + 4, p + 8, "sprite logical frame count")
        q = p + 8
        recs = []
        frames = []
        for i in range(n):                       # :18-32
            r = q + 0x70 * i
            for v in range(4):
                cov.add(r + 16 * v, r + 16 * v + 12, "frame vertex xyz")
                cov.add(r + 16 * v + 12, r + 16 * v + 16, "frame unread")
            cov.add(r + 0x40, r + 0x60, "frame texture uv")
            cov.add(r + 0x60, r + 0x64, "frame colour rgba")
            cov.add(r + 0x64, r + 0x6c, "frame unread")
            cov.add(r + 0x6c, r + 0x6e, "frame flags, texture index")
            cov.add(r + 0x6e, r + 0x70, "frame unread")
            recs.append((d[r + 0x6c], d[r + 0x6d]))
            frames.append(sprite_frame(d, r))
        q += 0x70 * n
        if q + tc > len(d):
            raise FormatError("sprite texture ids past the end")
        cov.add(q, q + tc, "sprite texture ids")  # :33-34
        return q + tc, {"records": recs, "frames": frames, "textures": list(d[q:q + tc]), "logical": logical,
                        "byte3": b3}
    if kind == K_SEQUENCE:                       # Efx_ReadSpriteSequenceResourcePayload.c
        n = U("<H", d, p)[0]                     # :19
        cov.add(p, p + 2, "sequence count")
        q = p + 2
        ents = []
        for i in range(n):                       # :21-42
            e = q + 16 * i
            cov.add(e, e + 8, "sequence xy offset")
            cov.add(e + 8, e + 10, "sequence op, duration")
            cov.add(e + 10, e + 12, "sequence frame")
            cov.add(e + 12, e + 14, "sequence jump target")
            cov.add(e + 14, e + 16, "sequence unread")
            ents.append(U("<iiBBhhH", d, e))
        return q + 16 * n, {"entries": ents}
    if kind == K_OAM:                            # Efx_ReadOamSpriteResourcePayload.c
        fc = d[p]                                # :42
        cov.add(p, p + 1, "oam frame count")
        q = p + 1
        parts = 0
        for f in range(fc):
            pc = d[q]                            # :53
            cov.add(q, q + 1, "oam part count")
            q += 1
            for _ in range(pc):                  # :64-68
                cov.add(q, q + 5, "oam part fields")
                cov.add(q + 5, q + 6, "oam part copied, no reader")
                cov.add(q + 6, q + 9, "oam part fields")
                cov.add(q + 9, q + 10, "oam part copied, no reader")
                cov.add(q + 10, q + 11, "unread")
                cov.add(q + 11, q + 14, "oam part fields")
                cov.add(q + 14, q + 15, "unread")
                cov.add(q + 15, q + 18, "oam part fields")
                cov.add(q + 18, q + 20, "unread")
                q += 0x14
                parts += 1
        g = U("<I", d, q)[0]                     # :77
        cov.add(q, q + 4, "oam graphics size")
        cov.add(q + 4, q + 4 + g, "oam graphics")
        return q + 4 + g, {"frames": fc, "parts": parts, "graphics": g}
    if kind == K_BG3:                            # Efx_ReadBg3ResourcePayload.c
        w, h, f, n = U("<IIHI", d, p)            # :12-15
        cov.add(p, p + 14, "bg3 header")
        q = p + 14
        if f == 8:                               # :17-24
            cov.add(q, q + 0x200, "bg3 palette")
            q += 0x200
        cov.add(q, q + n, "bg3 screen data")
        return q + n, {"w": w, "h": h, "format": f, "bytes": n}
    if kind == K_COLOR:                          # Color_ReadTransferResourcePayload.c
        a, b, n = U("<HBI", d, p)                # :21-23
        cov.add(p, p + 7, "colour header")
        cov.add(p + 7, p + 7 + n, "colour data")  # :26 (the function returns p + 7, :28)
        return p + 7 + n, {"bytes": n}
    if kind == K_MESH:                           # Efx_ReadMeshResourcePayload.c
        fl = d[p]                                # :23-26
        tri, quad, vc, dc, cc, tcp, trc, h1e = U("<8H", d, p + 2)   # :27-34
        cov.add(p, p + 1, "mesh flags")
        cov.add(p + 1, p + 2, "unread")
        cov.add(p + 2, p + 18, "mesh counts")
        q = p + 18
        for n, lab in ((vc * 16, "mesh vertices"), (dc * 16, "mesh directions"), (cc * 4, "mesh colours"),
                       (tcp * 8, "mesh uv pairs"), (h1e * 0x14, "mesh 0x14 records")):   # :36-87
            cov.add(q, q + n, lab)
            q += n
        if fl & 1:                               # :88-104
            n = (tri * 3 + quad * 4) * 2
            cov.add(q, q + 2 * n, "mesh index lists")
            q += 2 * n
        cov.add(q, q + tri + quad, "mesh primitive bytes")   # :105-112
        q += tri + quad
        cov.add(q, q + trc, "mesh texture ids")  # :113-121
        return q + trc, {"flags": fl}
    raise FormatError("resource kind 0x%x has no reader" % kind)


# ------------------------------------------------------------ VM records
#
# Node (0x800), element (0xa00) and transform (0x700) chunk bodies are
# "u16 id, u8 kind, u8 unread, record". The chunk's offset word is the
# record's fixed part; the bytes after it (the "pool") hold the curve
# tables. *_RelocateByKind adds (record + offset word) to every curve
# descriptor's two table offsets (Curve_RelocateChannelTables.c:6-7), so a
# table offset is relative to the pool start. Layouts below are per kind,
# from the relocators; docs/formats/efx.md has the field tables.

# Curve groups: size in bytes (Curve_Relocate*.c return values).
CURVE_SIZE = {"chan": 0x10, "lin": 0x10, "vec": 0x34, "col": 0x44, "attach": 0x84, "ctrl": 0x80, "comp": 0xd8}
# Record end returned by each relocator, per (type, kind); the offset word is
# that rounded up to 16 in every ROM record (checked).
TABLE_SIZE = {T_NODE: 0x80, T_ELEMENT: 0x80, T_TRANSFORM: 0x20}   # *_InitTable.c (0x200 / 0x200 / 0x80 bytes of pointers)
ID_OFFSET = {T_NODE: (0x220, 0x222), T_ELEMENT: (0x42, 0x44), T_TRANSFORM: (0x9c, 0x9e)}  # *_Bind.c, *_Allocate.c


def _node_common():
    # EfxNodeResource_RelocateCommonTables.c:11-25
    L = [(0x00, "lin", "emission count"), (0x10, "lin", "emission interval"), (0x20, "lin", "element lifetime"),
         (0x30, "chan", "element motion value 0"), (0x40, "chan", "element motion value 1"), (0x50, "chan", "element motion value 2"),
         (0x60, "chan", "emission speed"), (0x70, "vec", "emission position"), (0xa4, "vec", "emission rotation"),
         (0xd8, "vec", "position delta step"), (0x10c, "vec", "position delta step change"),
         (0x140, "vec", "base rotation"), (0x174, "vec", "rotation step"), (0x1a8, "vec", "base scale"),
         (0x1dc, "col", "colour modulation")]
    return L


def _el_base():
    # EfxElementResource_RelocateBaseChannels.c
    return [(0x00, "chan", "motion channel 0"), (0x10, "chan", "motion channel 1"),
            (0x20, "chan", "motion channel 2"), (0x30, "lin", "draw control value")]


NODE_LAYOUT = {
    0: (0x27c, []),
    1: (0x27c, []),
    2: (0x314, [(0x27c, "chan", "base radius"), (0x28c, "chan", "radius"), (0x29c, "chan", "y rotation range"),
                (0x2ac, "vec", "radial rotation"), (0x2e0, "vec", "planar scale")]),
    3: (0x338, [(0x27c, "chan", "base radius"), (0x28c, "chan", "radius"), (0x29c, "vec", "rotation variation"),
                (0x2d0, "vec", "position rotation"), (0x304, "vec", "scale")]),
    4: (0x318, [(0x27c, "vec", "box dimensions"), (0x2b0, "vec", "box rotation"), (0x2e4, "vec", "box scale")]),
    5: (0x324, [(0x27c, "chan", "base radius"), (0x28c, "chan", "radius"), (0x29c, "chan", "y rotation range"),
                (0x2ac, "chan", "axial offset"), (0x2bc, "vec", "position rotation"), (0x2f0, "vec", "scale")]),
    6: (0x324, [(0x27c, "chan", "base radius"), (0x28c, "chan", "radius"), (0x29c, "chan", "x rotation range"),
                (0x2ac, "chan", "z rotation range"), (0x2bc, "vec", "position rotation"), (0x2f0, "vec", "scale")]),
    7: (0x304, [(0x27c, "chan", "radius"), (0x28c, "lin", "step count"), (0x29c, "vec", "radial rotation"),
                (0x2d0, "vec", "radial scale")]),
    8: (0x3a4, [(0x27c, "vec", "point table rotation"), (0x2b0, "vec", "point table scale"),
                (0x2e4, "chan", "point table selector")]),
}

ELEMENT_LAYOUT = {
    0: (0x50, []),
    2: (0x174, [(0x50, "col", "colour"), (0x94, "vec", "rotation"), (0xc8, "vec", "scale"),
                (0xfc, "lin", "depth bias"), (0x11c, "lin", "unread lin")]),
    5: (0x560, [(0x50, "col", "colour"), (0x94, "vec", "rotation"), (0xc8, "vec", "scale"),
                (0xfc, "vec", "position"), (0x130, "chan", "mesh selector"), (0x140, "lin", "depth bias"),
                (0x150, "comp", "component 0"), (0x228, "comp", "component 1"), (0x300, "comp", "component 2"),
                (0x3d8, "comp", "component 3")]),
    0xa2: (0x3b0, [(0x50, "col", "ortho colour"),
                   (0x94, "vec", "ortho A vector 0"), (0xc8, "vec", "ortho B vector 0"),
                   (0xfc, "chan", "ortho A channel"), (0x10c, "chan", "ortho B channel"),
                   (0x11c, "vec", "ortho A vector 1"), (0x150, "vec", "ortho B vector 1"),
                   (0x184, "vec", "ortho A vector 2"), (0x1b8, "vec", "ortho B vector 2"),
                   (0x1ec, "comp", "ortho A component"), (0x2c4, "comp", "ortho B component")]),
    0xd: (0x15c, [(0x50, "col", "colour"), (0x94, "vec", "position"), (0xc8, "vec", "rotation"),
                  (0xfc, "vec", "scale"), (0x130, "lin", "blend coefficient a"), (0x140, "lin", "blend coefficient b")]),
    0xe: (0x158, [(0x50, "col", "colour"), (0x94, "vec", "position"), (0xc8, "vec", "rotation"),
                  (0xfc, "vec", "scale"), (0x130, "lin", "blend coefficient a"), (0x140, "lin", "blend coefficient b")]),
    0xd2: (0x90, [(0x50, "chan", "hblank 0"), (0x60, "chan", "hblank 1"), (0x70, "chan", "hblank 2")]),
    0xd4: (0x100, [(0x50, "vec", "rotation"), (0x84, "vec", "scale"), (0xb8, "col", "colour")]),
    0xd5: (0x104, [(0x50, "col", "colour"), (0x94, "vec", "layer offset"), (0xc8, "vec", "layer roll")]),
    0xd6: (0xa8, [(0x50, "col", "fog colour"), (0x94, "chan", "fog channel")]),
    0xf: (0x2bc, [(0x50, "vec", "position"), (0x84, "col", "colour"), (0xc8, "lin", "depth bias"),
                  (0xd8, "lin", "ribbon value 0"), (0xe8, "lin", "ribbon value 1"), (0xf8, "lin", "ribbon value 2"),
                  (0x108, "comp", "component 0"), (0x1e0, "comp", "component 1")]),
    0x10: (0x1a8, [(0x50, "col", "colour"), (0x94, "vec", "rotation"), (0xc8, "vec", "scale"),
                   (0xfc, "lin", "value 0"), (0x10c, "vec", "position"), (0x140, "lin", "value 1"),
                   (0x150, "lin", "value 2"), (0x160, "col", "clear colour")]),
}
# Element kinds 1, 3, 4, 6-12: no relocator (EfxElementResource_RelocateByKind.c:31-32),
# no element pool (EfxNode_Initialize.c:120-131) and no initializer
# (EfxElement_InitializeByKind.c:22).

TRANSFORM_LAYOUT = {
    # EfxTransformResource_RelocateVectorCurves.c: three vectors at 0, 0x34, 0x68
    0: (0x130, [(0xac, "attach", "attached position")]),
    1: (0x1c4, [(0xac, "chan", "path weight"), (0xbc, "attach", "start position"),
                (0x140, "attach", "end position")]),
    2: (0x244, [(0xac, "attach", "start position"), (0x130, "attach", "end position"),
                (0x1b4, "ctrl", "control point"), (0x234, "chan", "path parameter")]),
    3: (0x2c4, [(0xac, "attach", "start position"), (0x130, "attach", "end position"),
                (0x1b4, "ctrl", "control point 1"), (0x234, "ctrl", "control point 2"),
                (0x2b4, "chan", "path channel")]),
}
TRANSFORM_COMMON = [(0x00, "vec", "position"), (0x34, "vec", "rotation"), (0x68, "vec", "scale")]


# Scalar fields: (offset, size, label). Bytes of the fixed part that neither a
# curve group nor a field covers are "no reader found"; bytes between the
# relocator's end and the offset word are labelled separately (stale bytes in
# the ROM). Readers per field: docs/formats/efx.md.
NODE_FIELDS = [
    (0x220, 2, "node id"), (0x222, 1, "node kind"), (0x223, 1, "node transform binding mode"),
    (0x226, 2, "node transform resource id"), (0x228, 16, "node activation node ids"),
    (0x238, 8, "node activation kinds"), (0x240, 16, "node activation thresholds"),
    (0x251, 1, "node rotation order"), (0x252, 2, "node element capacity"),
    (0x264, 1, "node mode bits"), (0x265, 1, "node flags"), (0x266, 16, "node activation element ids"),
    (0x276, 1, "node flags 2")]
NODE_KIND_FIELDS = {8: [(0x2f4, 0x20, "node mesh numbers"), (0x324, 0x80, "node pointer slots (written at relocation)")]}
ELEMENT_FIELDS = [
    (0x40, 2, "element evaluation modulus"), (0x42, 2, "element id"), (0x44, 1, "element kind"),
    (0x47, 1, "element wrap evaluation index"), (0x48, 1, "element rotation order"), (0x49, 1, "element flags"),
    (0x4a, 1, "element flags 2"), (0x4b, 1, "element flags 3"), (0x4d, 1, "element draw toggle threshold")]
ELEMENT_KIND_FIELDS = {
    2: [(0x4e, 1, "sprite position curve flag"), (0x12c, 2, "sprite flags"), (0x130, 1, "sprite number"),
        (0x131, 1, "sprite sequence number"), (0x132, 2, "sprite colour offset range"),
        (0x134, 8, "sprite pointer slots (written at relocation)"), (0x170, 1, "sprite fixed depth flag")],
    5: [(0x4b0, 0x20, "mesh numbers"), (0x4d0, 1, "mesh flags"), (0x4d1, 1, "mesh selection bound"),
        (0x4d3, 1, "mesh flags 2"), (0x4e0, 0x80, "mesh pointer slots (written at relocation)")],
    0xd: [(0x150, 1, "oam colour transfer number"), (0x151, 1, "oam sprite number"), (0x152, 1, "oam frame number"),
          (0x154, 8, "oam pointer slots (written at relocation)")],
    0xe: [(0x150, 1, "bg3 number"), (0x154, 4, "bg3 pointer slot (written at relocation)")],
    0xa2: [(0x3ac, 1, "ortho projection layer")],
    0xf: [(0x2b8, 1, "ribbon point count"), (0x2b9, 1, "ribbon history stride"), (0x2ba, 1, "ribbon flags")],
    0x10: [(0x1a4, 1, "dual 3d flags")],
    0xd4: [(0xfc, 1, "palette actor selection"), (0xfd, 1, "palette colour mode"), (0xfe, 1, "palette flags")],
    0xd5: [(0xfc, 1, "scene colour layer mask"), (0xfd, 1, "scene colour mode"), (0xfe, 1, "scene colour restore"),
           (0xff, 1, "scene flags"), (0x100, 3, "scene transform bytes")],
}
COMPONENT_FIELDS = [
    (0x88, 1, "component kind"), (0x89, 1, "component mesh number"), (0x8a, 1, "component texture number"),
    (0x8b, 1, "component second texture"), (0x8d, 1, "component sprite number"),
    (0x8e, 1, "component sprite sequence number"), (0x8f, 1, "component byte 8f"),
    (0x91, 1, "component vertex colour mode"), (0x92, 2, "component flags"), (0x94, 4, "component word 94"),
    (0x98, 0x14, "component pointer slots (written at relocation)"),
    (0xac, 8, "component texture offset bounds"), (0xb4, 4, "component texture repeat")]
ATTACH_FIELDS = [(0x3c, 1, "attachment kind"), (0x3d, 1, "attachment subselector"), (0x3e, 1, "attachment flags")]
CTRL_FIELDS = [(0x31, 1, "control point flags")]
TRANSFORM_FIELDS = [
    (0x9c, 2, "transform id"), (0x9e, 1, "transform kind"), (0x9f, 1, "transform orientation mode"),
    (0xa0, 1, "transform rotation order"), (0xa1, 1, "transform position mode"),
    (0xa2, 2, "transform curve position offset"), (0xa4, 2, "transform curve position limit"),
    (0xa7, 1, "transform mirror flag"), (0xa9, 3, "transform x rotation degrees")]


def scalar_fields(type_, kind, groups):
    """[(offset, size, label)] for the scalar fields of a record kind,
    including the fields inside component, attachment and control-point
    groups."""
    if type_ == T_NODE:
        out = list(NODE_FIELDS) + NODE_KIND_FIELDS.get(kind, [])
    elif type_ == T_ELEMENT:
        out = list(ELEMENT_FIELDS) + ELEMENT_KIND_FIELDS.get(kind, [])
    else:
        out = list(TRANSFORM_FIELDS)
    sub = {"comp": COMPONENT_FIELDS, "attach": ATTACH_FIELDS, "ctrl": CTRL_FIELDS}
    for off, g, name in groups:
        for a, n, lab in sub.get(g, []):
            out.append((off + a, n, lab))
    return out


def layout(type_, kind, rec=None):
    """(end, [(offset, group, name)]) for a record kind, or None if the
    relocator table has no entry for it. REC (the record bytes) resolves the
    one conditional group (element kind 2, byte 0x4e)."""
    if type_ == T_NODE:
        if kind not in NODE_LAYOUT:
            return None
        end, extra = NODE_LAYOUT[kind]
        return end, _node_common() + extra
    if type_ == T_ELEMENT:
        if kind not in ELEMENT_LAYOUT:
            return None
        end, extra = ELEMENT_LAYOUT[kind]
        groups = _el_base() + extra
        if kind == 2 and rec is not None and rec[0x4e] == 1:      # EfxElementResource_RelocateSpriteCurves.c:20-23
            groups = groups + [(0x13c, "vec", "sprite vector 2")]
        return end, groups
    if type_ == T_TRANSFORM:
        if kind not in TRANSFORM_LAYOUT:
            return None
        end, extra = TRANSFORM_LAYOUT[kind]
        return end, TRANSFORM_COMMON + extra
    return None


def curve_spans(group, off, name, rec, out, tables):
    """Label the bytes of curve group GROUP at OFF in REC; append
    (rec offset, size, label) to OUT and (pool offset, bytes, descriptor
    offset) to TABLES for every table a descriptor points at."""
    if group in ("chan", "lin"):
        t0, t1, l0, l1, n0, n1, fl = struct.unpack_from("<iiHHBBH", rec, off)
        out.append((off, 8, "curve table offsets"))           # Curve_RelocateChannelTables.c:6-7
        out.append((off + 8, 4, "curve loop lengths"))          # Curve_EvaluateTrack.c:13-16
        out.append((off + 12, 2, "curve point counts"))         # Curve_EvaluateChannel.c:10-23
        out.append((off + 14, 2, "curve variation mode"))       # Curve_ApplyRandomVariation.c:9
        for t, n in ((t0, n0), (t1, n1)):
            if n:
                tables.append((t, 8 * n, off))
        return
    if group == "vec":
        for i in range(3):
            curve_spans("chan", off + 16 * i, name, rec, out, tables)
        out.append((off + 0x30, 3, "vector group modes"))       # Curve_EvaluateVector.c:16-25
        out.append((off + 0x33, 1, "no reader found"))
        return
    if group == "col":
        for i in range(4):
            curve_spans("lin", off + 16 * i, name, rec, out, tables)
        out.append((off + 0x40, 1, "colour group flags"))       # Curve_EvaluateColorChannels.c:34-35
        out.append((off + 0x41, 3, "no reader found"))
        return
    if group == "attach":
        curve_spans("vec", off, name, rec, out, tables)          # Curve_RelocateAttachedPosition.c
        return
    if group == "ctrl":
        for i in range(3):
            curve_spans("chan", off + 16 * i, name, rec, out, tables)   # EfxTransformResource_RelocateControlPointCurves.c
        return
    if group == "comp":
        curve_spans("vec", off, name, rec, out, tables)          # EfxElementResource_RelocateComponentBlock.c:11-14
        curve_spans("col", off + 0x34, name, rec, out, tables)
        curve_spans("chan", off + 0x78, name, rec, out, tables)
        curve_spans("lin", off + 0xc8, name, rec, out, tables)
        return
    raise ValueError(group)


class Record(object):
    """A decoded node/element/transform record."""
    __slots__ = ("type", "id", "kind", "end", "groups", "spans", "tables", "problems", "refs", "notes")


def decode_record(type_, hid, hkind, rec, pool):
    """Decode record bytes REC (the fixed part) whose pool is the bytes POOL.
    Returns a Record; .spans are (rec offset, size, label) for the fixed part,
    .tables (pool offset, size, descriptor offset), .problems strings."""
    r = Record()
    r.type, r.id, r.kind = type_, hid, hkind
    r.spans, r.tables, r.problems, r.refs, r.notes = [], [], [], [], []
    lay = layout(type_, hkind, rec)
    if lay is None:
        r.end, r.groups = None, []
        r.problems.append("kind 0x%x has no relocator" % hkind)
        return r
    r.end, r.groups = lay
    if len(rec) != (r.end + 15) & ~15:
        r.problems.append("record size 0x%x, relocator end 0x%x" % (len(rec), r.end))
        if len(rec) < r.end:
            return r
    slot = hid & 0xff if type_ == T_TRANSFORM else hid          # EfxTransformResource_Bind.c:8
    if slot >= TABLE_SIZE[type_]:
        r.problems.append("id %d outside the table (0-%d)" % (hid, TABLE_SIZE[type_] - 1))
    for off, g, name in r.groups:
        curve_spans(g, off, name, rec, r.spans, r.tables)
    for a, n, lab in scalar_fields(type_, hkind, r.groups):
        r.spans.append((a, n, lab))
    unread = fill_gaps(r.spans, r.end, "no reader found")
    r.spans += unread + [(r.end, len(rec) - r.end, "past the relocator end, no reader found")]
    for t, n, d in r.tables:
        if t < 0 or t + n > len(pool):
            r.problems.append("curve at 0x%x: table 0x%x+%d outside the pool (%d bytes)" % (d, t, n, len(pool)))
            continue
        # Curve_EvaluateTrack.c:17-33 interpolates from the previous point:
        # keys must ascend strictly (equal keys divide by zero) and the first
        # key must not exceed the tick (x >= 0), or the previous point is
        # uninitialised. Grouped vectors call it even for one point.
        keys = [struct.unpack_from("<i", pool, t + 8 * i)[0] for i in range(n // 8)]
        if keys[0] < 0:
            r.notes.append("curve first key < 0")
        if keys[0] > 0:
            r.problems.append("curve at 0x%x: first key %d > 0" % (d, keys[0]))
        if any(keys[i] >= keys[i + 1] for i in range(len(keys) - 1)):
            r.problems.append("curve at 0x%x: keys not strictly ascending" % d)
    r.refs = record_refs(type_, hkind, rec, r.groups)
    for what, tab, v in r.refs:
        if tab in TABLE_SIZE and v >= TABLE_SIZE[tab]:
            r.problems.append("%s %d outside the %s table (0-%d)" % (what, v, TYPE_NAMES[tab], TABLE_SIZE[tab] - 1))
    io, ko = ID_OFFSET[type_]
    rid = struct.unpack_from("<H", rec, io)[0]
    if rid != slot or rec[ko] != hkind & 0xff:
        r.problems.append("record id/kind %d/0x%x, header %d/0x%x" % (rid, rec[ko], hid, hkind))
    return r


def record_refs(type_, kind, rec, groups):
    """[(what, table, value)] for the nonzero ids a record names: TABLE is
    T_NODE / T_ELEMENT / T_TRANSFORM (an index into that resource table) or a
    0xb00 payload kind (a resource number, looked up by key (0, kind,
    number) with Efx_FindResourceNodeByKeyParts)."""
    out = []
    def add(what, tab, v):
        if v:
            out.append((what, tab, v))
    if type_ == T_NODE:
        add("transform resource id", T_TRANSFORM, struct.unpack_from("<H", rec, 0x226)[0])   # EfxTransform_Create.c:11
        for i in range(8):
            add("activation node id", T_NODE, struct.unpack_from("<H", rec, 0x228 + 2 * i)[0])  # EfxNode_ProcessActivationSlots.c:27, :39
            add("activation element id", T_ELEMENT, struct.unpack_from("<H", rec, 0x266 + 2 * i)[0])  # EfxNode_ActivateFromResources.c:23
        if kind == 8:
            for i in range(0x20):
                add("point-table mesh", K_MESH, rec[0x2f4 + i])      # EfxNodeResource_RelocatePointTableEmissionTables.c:22-23
    elif type_ == T_ELEMENT:
        if kind == 2:                                    # EfxElementResource_RelocateSpriteCurves.c:18-19
            add("sprite", K_SPRITE, rec[0x130])
            add("sprite sequence", K_SEQUENCE, rec[0x131])
        elif kind == 5:                                  # EfxElementResource_RelocateAndResolveReferences.c:34-43
            for i in range(0x20):
                add("mesh", K_MESH, rec[0x4b0 + i])
        elif kind == 0xd:                                # EfxElementResource_RelocateOamSpriteChannels.c:19-20
            add("colour transfer", K_COLOR, rec[0x150])
            add("oam sprite", K_OAM, rec[0x151])
        elif kind == 0xe:                                # EfxElementResource_RelocateBg3Curves.c:19
            add("bg3", K_BG3, rec[0x150])
        for off, g, _ in groups:
            if g != "comp":
                continue
            ck = rec[off + 0x88]                         # EfxElementResource_ResolveComponentReferences.c:8-41
            if ck == 1:
                add("component mesh", K_MESH, rec[off + 0x89])
            elif ck == 2:
                add("component texture", K_TEXTURE, rec[off + 0x8a])
                b = rec[off + 0x8b]
                add("component second texture", 0x53 if b & 0x80 else K_TEXTURE, b & 0x7f if b & 0x80 else b)
            elif ck == 3:
                add("component sprite", K_SPRITE, rec[off + 0x8d])
                add("component sprite sequence", K_SEQUENCE, rec[off + 0x8e])
    return out


def fill_gaps(spans, size, label):
    """Spans for the bytes of [0, SIZE) no span covers."""
    out, pos = [], 0
    for a, n, _ in sorted(spans):
        if a > pos:
            out.append((pos, a - pos, label))
        pos = max(pos, a + n)
    if pos < size:
        out.append((pos, size - pos, label))
    return out


def merge_tables(tables):
    """Union of table spans (several descriptors can share one table)."""
    out = []
    for a, n, _ in sorted(tables):
        if out and a <= out[-1][1]:
            out[-1][1] = max(out[-1][1], a + n)
        else:
            out.append([a, a + n])
    return out


class EfxFile(object):
    def __init__(self, data):
        self.data = d = data
        if d[:8] not in MAGICS:
            raise FormatError("no EFX magic")
        self.version = MAGICS[d[:8]]
        self.cov = ffta2sprite.Cover(len(d))
        self.cov.add(0, 8, "magic")                       # version check in Efx_ParseResource
        self.cov.add(8, 16, "file header, no reader")
        self.word8, self.word12 = U("<II", d, 8)
        self.chunks = []
        self.stale = 0
        p = HEADER
        while p != len(d):                                # :50-52, :249-252
            c = Chunk()
            c.offset = p
            c.length, c.cls, c.type, c.body_size = U("<iHHI", d, p)
            if c.length < CHUNK_HEADER + 4 or p + c.length > len(d):
                raise FormatError("chunk at 0x%x: length %d" % (p, c.length))
            c.key = c.kind = c.payload_end = c.info = c.record = c.entry = None
            self.cov.add(p, p + 12, "chunk header")
            self._body(c)
            self.chunks.append(c)
            p += c.length

    def _gap(self, a, b, align_from):
        """Bytes after what the reader consumed up to the chunk end."""
        if b <= a:
            return
        d = self.data
        if (b - align_from) % 16 == 0 and b - a < 16:
            self.cov.add(a, b, "alignment pad" if not any(d[a:b]) else "alignment pad (stale bytes)")
        else:
            self.cov.add(a, b, "unread")

    def _body(self, c):
        d, p, end = self.data, c.offset, c.offset + c.length
        s = p + CHUNK_HEADER
        if c.cls != 0x100:
            self.cov.add(s, end, "chunk class 0x%x body, not parsed" % c.cls)
            return
        if c.type in (T_NODE, T_ELEMENT, T_TRANSFORM):
            self.cov.add(s, s + 3, "record id, kind")
            self.cov.add(s + 3, s + 4, "unread")
            # The header word is the size of the fixed part; the relocators
            # get record + word as the pool base (EfxNodeResource_Bind.c:13,
            # EfxElementResource_Bind.c:14, EfxTransformResource_Bind.c:12-13 and
            # the Copy variants).
            split = s + 4 + c.body_size
            if split > end:
                raise FormatError("%s at 0x%x: relocation offset 0x%x past the chunk" % (TYPE_NAMES[c.type], p, c.body_size))
            hid, hkind = U("<HB", d, s)
            rec = d[s + 4:split]
            c.record = r = decode_record(c.type, hid, hkind, rec, d[split:end])
            base = s + 4
            for a, n, lab in r.spans + fill_gaps(r.spans, len(rec), TYPE_NAMES[c.type] + " record, kind not decoded"):
                self.cov.add(base + a, base + a + n, lab)
            tabs = merge_tables([t for t in r.tables if 0 <= t[0] and t[0] + t[1] <= end - split])
            for a, b in tabs:
                self.cov.add(split + a, split + b, "curve tables")
            for a, n, lab in fill_gaps([(a, b - a, "") for a, b in tabs], end - split, ""):
                if split + a + n == end and n < 16 and (end - p) % 16 == 0 and a + n > (tabs[-1][1] if tabs else 0):
                    self._gap(split + a, end, p)
                else:
                    self.cov.add(split + a, split + a + n, "pool, no curve table")
        elif c.type == T_SEQ:
            self.cov.add(s, s + 1, "unread")
            self.cov.add(s + 1, s + 2, "sequence index")
            self.cov.add(s + 2, s + 4, "unread")
            for a, n, lab in DESCRIPTOR_FIELDS + fill_gaps(DESCRIPTOR_FIELDS, 0x2c, "no reader found"):
                self.cov.add(s + 4 + a, s + 4 + a + n, lab)
            c.info = descriptor_info(d[s:s + 0x30])
            self.cov.add(s + 0x30, s + 0x70, "sequence slots (zeroed at bind)")
            self.cov.add(s + 0x70, end, "unread")
        elif c.type == T_SEQ_CMD:
            aux = d[s + 6]
            self.cov.add(s, s + 2, "sequence, command index")
            self.cov.add(s + 2, s + 4, "unread")
            self.cov.add(s + 4, s + 8, "command header")
            if s + 8 + aux > end:
                raise FormatError("sequence command at 0x%x: %d aux bytes past the chunk" % (p, aux))
            self.cov.add(s + 8, s + 8 + aux, "command transform ids")      # EfxCommand_StartPlayback
            self.cov.add(s + 8 + aux, end, "unread")
        elif c.type == T_SEQ_ENTRY:
            self.cov.add(s, s + 4, "entry indices")
            self.cov.add(s + 4, s + 0x10, "unread")
            c.entry = decode_entry(d[s:s + 4], d[s + 0x10:end])
            for a, n, lab in c.entry.spans:
                self.cov.add(s + 0x10 + a, s + 0x10 + a + n, lab)
        elif c.type == T_RESOURCE:
            c.key = U("<hBB", d, s)
            c.kind = c.key[1]
            self.cov.add(s, s + 4, "resource key")
            sub = ffta2sprite.Cover(end)
            c.payload_end, c.info = payload(c.kind, d, s + 4, sub)
            if c.payload_end > end:
                raise FormatError("resource at 0x%x: payload ends 0x%x past the chunk" % (p, c.payload_end - end))
            self.cov.spans.extend(sub.spans)
            self._gap(c.payload_end, end, p)
        else:
            self.cov.add(s, end, "type 0x%x body, not parsed" % c.type)


def describe_curve(rec, off):
    """One-line summary of the 16-byte curve descriptor at OFF."""
    t0, t1, l0, l1, n0, n1, fl = struct.unpack_from("<iiHHBBH", rec, off)
    return "n=%d/%d loop=%d/%d table=0x%x/0x%x mode=%d" % (n0, n1, l0, l1, t0, t1, (fl >> 4) & 15)


def dump_records(e, curves=False):
    """Lines describing every record chunk of EfxFile E."""
    out = []
    d = e.data
    for c in e.chunks:
        if c.type == T_SEQ and c.info is not None:
            ds = d[c.offset + 16:c.offset + 16 + 0x2c]
            ticks = struct.unpack_from("<9h", ds, 0x18)
            out.append("0x%06x sequence %d: initial %d at %d, timed %s at %s, completion %d (gate %d), attachment %d "
                       "(first %d, interval end %d), selectors %s, flags 0x%02x" % (
                           c.offset, c.info["seq"], ds[1], ticks[0], list(ds[2:8]), list(ticks[1:7]), ds[8], ds[0x15],
                           ds[9], ticks[7], struct.unpack_from("<h", ds, 0x2a)[0], list(ds[0xa:0x15]), ds[0x16]))
        en = c.entry
        if en is not None:
            b = d[c.offset + 28:c.offset + c.length]
            out.append("0x%06x sequence entry %d/%d/%d kind %d %s, flags 0x%02x, ticks %d-%d%s" % (
                c.offset, en.seq, en.cmd, en.index, en.kind, ENTRY_KINDS.get(en.kind, "?"), b[5], en.start, en.end,
                "" if not en.problems else "  PROBLEMS: " + "; ".join(en.problems)))
            if en.kind == E_NODE:
                out.append("    node %d element %d lifetime mode %d flags2 0x%02x" % (en.node, en.element, b[2], b[0x14]))
            for i, (op, tick) in enumerate(en.events):
                o = 0x14 + i * EVENT_RECORD
                args = []
                for a, m, lab in EVENT_ARGS.get(op, []):
                    raw = b[o + a:o + a + m]
                    args.append("%s=%s" % (lab[6:], raw.split(b"\0")[0].decode("latin-1") if m == 0x18
                                           else "0x%x" % int.from_bytes(raw, "little")))
                out.append("    event %2d tick %4d op %2d %-34s flags 0x%02x %s" % (
                    i, tick, op, EVENT_OPS.get(op, "not handled"), b[o + 0x30], " ".join(args)))
        r = c.record
        if r is None:
            continue
        s = c.offset + 16
        rec = d[s:s + c.body_size]
        out.append("0x%06x %s id %d kind 0x%x%s" % (c.offset, TYPE_NAMES[c.type], r.id, r.kind,
                                                      "" if not r.problems else "  PROBLEMS: " + "; ".join(r.problems)))
        for a, n, lab in sorted(r.spans):
            if n <= 0 or lab.startswith("curve ") or lab in ("vector group modes", "colour group flags"):
                continue
            if n <= 4:
                v = int.from_bytes(rec[a:a + n], "little")
                val = "0x%x" % v
            else:
                val = rec[a:a + n].hex()
            out.append("    +0x%03x %-3d %-44s %s" % (a, n, lab, val))
        if curves:
            for off, g, name in r.groups:
                subs = {"chan": [0], "lin": [0], "vec": [0, 16, 32], "col": [0, 16, 32, 48], "attach": [0, 16, 32],
                        "ctrl": [0, 16, 32], "comp": [0, 16, 32, 0x34, 0x44, 0x54, 0x64, 0x78, 0xc8]}[g]
                used = [x for x in subs if rec[off + x + 12] or rec[off + x + 13]]
                if not used:
                    continue
                out.append("    +0x%03x %-6s %s" % (off, g, name))
                for x in used:
                    out.append("        +0x%03x %s" % (off + x, describe_curve(rec, off + x)))
    return out


# ------------------------------------------------------------ sequence descriptors
#
# 0x600 body +4 is the sequence descriptor: 0x2c bytes copied
# (EfxSequenceResource_CopyHeader.c:8) or bound in place
# (EfxSequenceResource_BindDescriptor.c:6-15), then the 16 command slots.
# Readers: EfxSequence_Update.c (view :4-18), EfxSequence_Init.c (:18-30),
# EfxSequence_Restart.c (:3-15), EfxSequenceResource_UpdateLastSelector.c,
# Efx_StartInstanceSequence (EfxHandleSequencePresentationRuntime.c:114-117).

DESCRIPTOR_FIELDS = [
    (0x00, 1, "sequence descriptor index"), (0x01, 1, "sequence initial command"),
    (0x02, 6, "sequence timed commands"), (0x08, 1, "sequence completion command"),
    (0x09, 1, "sequence attachment command"), (0x0a, 11, "sequence selector commands"),
    (0x15, 1, "sequence completion gate"), (0x16, 1, "sequence flags"),
    (0x18, 2, "sequence initial command tick"), (0x1a, 12, "sequence timed command ticks"),
    (0x26, 2, "sequence first attachment tick"), (0x2a, 2, "sequence attachment interval end tick")]
DESCRIPTOR_COMMANDS = [("initial", 1, 1), ("timed", 2, 6), ("completion", 8, 1), ("attachment", 9, 1),
                       ("selector", 0x0a, 11)]


def bound_command_slot(limit):
    """Bytes the bound path reserves for a 0x610 chunk whose command header
    byte 3 is LIMIT: 0x64 - (16 - n) * 4, n = LIMIT or 16
    (the sizing, copy, and bind loops in Efx_ParseResource)."""
    return 0x64 - (0x10 - (limit or 0x10)) * 4


def descriptor_info(body):
    """{'seq', 'index', 'commands': [(what, command index)], 'problems'} for
    a 0x600 body (the first 0x30 bytes)."""
    ds = body[4:]
    info = {"seq": body[1], "index": ds[0], "commands": [], "problems": []}
    for what, off, n in DESCRIPTOR_COMMANDS:
        for i in range(n):
            v = ds[off + i]
            if v:
                info["commands"].append((what, v))
                if v >= 0x10:                                   # 16 command slots, descriptor +0x2c
                    info["problems"].append("%s command %d outside the 16 slots" % (what, v))
    if body[1] >= 0x80:                                         # include/efx_sequence_resource.h:69-73
        info["problems"].append("sequence index %d outside the table (128)" % body[1])
    if ds[0] != body[1]:
        info["problems"].append("descriptor index %d, header sequence %d" % (ds[0], body[1]))
    return info


# ------------------------------------------------------------ sequence entries
#
# 0x620 body +16 is the entry, copied whole into the command's entry slot
# (EfxSequenceResource_CopyCommandEntry and EfxSequenceResource_BindCommandEntry).
# EfxCommand_GetEntryBodyByKind dispatches on entry byte 1 without modifying
# the entry. Both callers discard the resulting address.
# Command playback shares the entry prefixes in include/efx_sequence_resource.h.
# EfxCommand_ExecuteTimedEvents in EfxTimedEvents.c reads kind 2.
# EfxTimedEventRecord from include/efx_timed_event.h is also used
# by EfxAudio_PlaySoundEvent and EfxPool_ImportLoadedResource.

E_NODE, E_TIMED = 1, 2
ENTRY_KINDS = {0: "entry", 1: "node activation", 2: "timed events"}
EVENT_RECORD = 0x34
EVENT_OPS = {3: "signal attachment target", 4: "signal primary target", 5: "play sound", 0x27: "play sound",
             6: "release sound archives", 8: "release other commands", 10: "resume map texture animation",
             11: "pause map texture animation", 13: "start effect instance", 21: "fade actors and map to white",
             22: "scene state 1 to 2", 26: "realign attachment trigger ticks", 28: "fade to white",
             29: "fade to black", 0x29: "fade out other commands", 0x2a: "release other nodes and transforms",
             0x2b: "camera move"}
# Argument fields per opcode beyond the common ones (offset, size, label).
EVENT_ARGS = {
    5: [(0x12, 0x18, "event sound archive name"), (0x2a, 1, "event sound sequence number"),
        (0x2c, 4, "event sound player slot (written at load)")],
    13: [(4, 4, "event instance argument"), (8, 4, "event sequence index")],
    21: [(4, 4, "event fade ticks")], 26: [(4, 4, "event trigger tick")],
    28: [(4, 4, "event fade ticks")], 29: [(4, 4, "event fade ticks")],
    0x29: [(4, 4, "event fade ticks")], 0x2b: [(4, 4, "event camera steps"), (8, 1, "event camera mode")],
}
EVENT_ARGS[0x27] = EVENT_ARGS[5]


class Entry(object):
    __slots__ = ("seq", "cmd", "index", "kind", "spans", "problems", "node", "element", "events", "start", "end")


def decode_entry(head, b):
    """Decode a 0x620 chunk: HEAD = body bytes 0-3, B = the entry (body
    +16 to the chunk end). .spans are (entry offset, size, label)."""
    e = Entry()
    e.seq, e.cmd, e.index = head[0], head[1], head[2]
    e.spans, e.problems, e.events = [], [], []
    e.node = e.element = None
    if len(b) < 0x10:
        raise FormatError("sequence entry of %d bytes" % len(b))
    e.kind = b[1]
    e.start, e.end = struct.unpack_from("<ii", b, 8)
    sp = e.spans
    sp += [(0, 1, "entry index"), (1, 1, "entry kind"), (2, 1, "entry node lifetime mode"),
           (5, 1, "entry flags"), (8, 4, "entry start tick"), (12, 4, "entry end tick")]
    if e.seq >= 0x80 or e.cmd >= 0x10:      # include/efx_sequence_resource.h:63-73
        e.problems.append("sequence %d / command %d outside the tables (128 / 16)" % (e.seq, e.cmd))
    if b[0] != e.index or (head[3] & 0xff) != e.kind:
        e.problems.append("entry index/kind %d/%d, header %d/%d" % (b[0], e.kind, e.index, head[3]))
    if e.kind not in ENTRY_KINDS:
        e.problems.append("entry kind %d has no handler" % e.kind)
    elif e.kind == E_NODE:
        if len(b) < 0x15:
            raise FormatError("node activation entry of %d bytes" % len(b))
        e.node, e.element = struct.unpack_from("<HH", b, 0x10)
        sp += [(0x10, 2, "entry node id"), (0x12, 2, "entry element id"), (0x14, 1, "entry flags 2")]
        for what, tab, v in (("node", T_NODE, e.node), ("element", T_ELEMENT, e.element)):
            if v >= TABLE_SIZE[tab]:
                e.problems.append("entry %s id %d outside the table" % (what, v))
    elif e.kind == E_TIMED:
        if len(b) < 0x14:
            raise FormatError("timed-event entry of %d bytes" % len(b))
        n, cap = b[0x10], b[0x11]
        sp += [(0x10, 1, "entry event count"), (0x11, 1, "entry event capacity")]
        if n > cap or 0x14 + cap * EVENT_RECORD > len(b):
            e.problems.append("%d events, capacity %d, in %d bytes" % (n, cap, len(b)))
            cap = min(cap, (len(b) - 0x14) // EVENT_RECORD)
            n = min(n, cap)
        last = None
        for i in range(cap):
            o = 0x14 + i * EVENT_RECORD
            if i >= n:
                sp.append((o, EVENT_RECORD, "unused event slot, no reader"))
                continue
            op = b[o]
            tick = struct.unpack_from("<H", b, o + 2)[0]
            e.events.append((op, tick))
            sp += [(o, 1, "event opcode"), (o + 2, 2, "event trigger tick"), (o + 0x30, 1, "event flags")]
            for a, m, lab in EVENT_ARGS.get(op, []):
                sp.append((o + a, m, lab))
            if last is not None and tick < last:           # EfxTimedEvents.c: stops at the first later event
                e.problems.append("event %d: trigger tick %d before %d" % (i, tick, last))
            last = tick
    for a, m, lab in fill_gaps(sp, len(b), "no reader found"):
        sp.append((a, m, lab))
    return e


def efx_refs(fs):
    out = []
    for r in fs.pc.entries():
        d = fs.pc.entry_bytes(r)
        if d[:3] == b"EFX":
            out.append((r, d))
    return out


LANGS = ("us", "de", "es", "fr")


def candidate_names(fs):
    """{ref id: [path]} for the paths the loaders build
    (Efx_GetResourceFileSize.c:23-57, Efx_ReadCommonResource.c:12-29) that
    resolve to an EFX file. Candidates only: the pc.idx hash (archive.md)."""
    pats = ["effect/common/c_all.efx", "effect/common/c_all_title.efx"]
    pats += ["effect/common/%s/c_all_%s.efx" % (l, k) for l in LANGS for k in ("worldmap", "auction")]
    for pre in ("effect/event/e", "effect/map_common/a", "effect/magic/m"):
        pats += ["%s%03u.efx" % (pre, i) for i in range(1000)]
    pats += ["effect/titleloop/%s/t%03u.efx" % (l, i) for l in LANGS for i in range(1000)]
    out = {}
    for pth in pats:
        r = fs.pc.resolve(pth)
        if r is not None and fs.pc.entry_bytes(r)[:3] == b"EFX":
            out.setdefault(r.id, []).append(pth)
    return out


def check(fs, out=sys.stdout):
    fails = []
    files = efx_refs(fs)
    cov, types, kinds, texfmt, vers = Counter(), Counter(), Counter(), Counter(), Counter()
    st, rkinds, rbytes, evops = Counter(), Counter(), Counter(), Counter()
    for r, d in files:
        try:
            e = EfxFile(d)
        except FormatError as ex:
            fails.append("%s: %s" % (r.id, ex))
            continue
        vers[e.version] += 1
        if e.word12 != len(d):
            st["header word 12 != file size"] += 1
        st["header word 8 = 0x%08x" % e.word8] += 1
        for p in e.cov.check():
            fails.append("%s: %s" % (r.id, p))
        cov.update(e.cov.totals())
        tex_ids = set()
        sprites = []
        for c in e.chunks:
            types[(c.cls, c.type)] += 1
            if c.record is not None:
                rkinds[(c.type, c.record.kind)] += 1
                for a, n, lab in c.record.spans:
                    cls = ("no reader found" if lab == "no reader found" else
                           "past the relocator end" if lab.startswith("past the relocator") else
                           "curve descriptors" if lab.startswith("curve ") or lab in ("vector group modes", "colour group flags") else
                           "fields")
                    rbytes[(c.type, cls)] += n
                for q in c.record.problems:
                    fails.append("%s: %s at 0x%x: %s" % (r.id, TYPE_NAMES[c.type], c.offset, q))
                for q in c.record.notes:
                    st[q] += 1
                st["curve tables checked (keys ascending, first key <= 0)"] += len(c.record.tables)
                if (c.record.id & 0xff if c.type == T_TRANSFORM else c.record.id) == 0:
                    st["record id 0 (Allocate picks a free slot)"] += 1
            if c.body_size != c.length - 0x10:
                st["body size != length - 16"] += 1
            if c.length % 16:
                st["length not a multiple of 16"] += 1
            if c.type == T_RESOURCE:
                kinds[c.kind] += 1
                if c.kind == K_TEXTURE:
                    texfmt[c.info["format"]] += 1
                    tex_ids.add((c.key[0], c.key[2]))
                if c.kind == K_SPRITE:
                    sprites.append(c)
        defined = {T_NODE: set(), T_ELEMENT: set(), T_TRANSFORM: set()}
        keys = set()
        for c in e.chunks:
            if c.record is not None:
                defined[c.type].add(c.record.id & 0xff if c.type == T_TRANSFORM else c.record.id)
            elif c.type == T_RESOURCE:
                keys.add((c.key[0], c.kind, c.key[2]))
        for c in e.chunks:
            if c.record is None:
                continue
            for what, tab, v in c.record.refs:
                found = v in defined[tab] if tab in defined else (0, tab, v) in keys
                st["%s %s: %s" % (TYPE_NAMES[c.type], what, "in the file" if found else "not in the file")] += 1
            if c.type == T_ELEMENT and c.record.kind == 2:
                st["sprite element position curve flag (0x4e) = %d" % d[c.offset + 16 + 0x4e]] += 1
            for off, g, _ in c.record.groups:
                if g == "comp":
                    st["%s component kind %d" % (TYPE_NAMES[c.type], d[c.offset + 16 + off + 0x88])] += 1
        seqs = set(d[c.offset + 13] for c in e.chunks if c.type == T_SEQ)
        cmds = {}
        for c in e.chunks:
            if c.type == T_SEQ_CMD:
                q = c.offset + 12
                cmds[(d[q], d[q + 1])] = d[q + 7] or 0x10       # playback defaults to 16 in EfxCommand_StartPlayback
                # Efx_ParseResource gives a bound 0x610 a 0x24 + 4 * limit
                # slot: chunk header, command header, 16 transform ids, then the
                # entry table BindCommandDescriptor zeroes. A longer chunk or more
                # than 16 transform ids would run into the table or the next slot.
                slot = bound_command_slot(d[q + 7])
                if d[q + 6] > 0x10:
                    fails.append("%s: command at 0x%x: %d transform ids (16 at most)" % (r.id, c.offset, d[q + 6]))
                if c.length > slot:
                    fails.append("%s: command at 0x%x: %d bytes, bound slot %d" % (r.id, c.offset, c.length, slot))
                st["command chunk bytes %d, bound slot %d" % (c.length, slot)] += 1
                st["command transform setup mode %d" % d[q + 5]] += 1
                for t in d[q + 8:q + 8 + d[q + 6]]:
                    if t >= TABLE_SIZE[T_TRANSFORM]:
                        fails.append("%s: command at 0x%x: transform id %d outside the table" % (r.id, c.offset, t))
                    st["command transform id: %s" % ("in the file" if t in defined[T_TRANSFORM] else "not in the file")] += 1
        for c in e.chunks:
            if c.type == T_SEQ and c.info is not None:
                where = "%s: sequence at 0x%x" % (r.id, c.offset)
                for q in c.info["problems"]:
                    fails.append("%s: %s" % (where, q))
                for what, v in c.info["commands"]:
                    if (c.info["seq"], v) not in cmds:
                        fails.append("%s: %s command %d not in the file" % (where, what, v))
                    st["sequence %s command in the file" % what] += 1
        for c in e.chunks:
            en = c.entry
            if en is None:
                continue
            where = "%s: sequence entry at 0x%x" % (r.id, c.offset)
            for q in en.problems:
                fails.append("%s: %s" % (where, q))
            st["sequence entry kind %d" % en.kind] += 1
            lim = cmds.get((en.seq, en.cmd))
            if lim is None:
                fails.append("%s: no 0x610 command %d/%d in the file" % (where, en.seq, en.cmd))
            elif not en.index < lim:
                fails.append("%s: entry index %d, command entry limit %d" % (where, en.index, lim))
            if en.seq not in seqs:
                fails.append("%s: no 0x600 sequence %d in the file" % (where, en.seq))
            if en.index == 0:
                st["sequence entry index 0 (never played)"] += 1
            if en.start > en.end:
                st["sequence entry start tick > end tick"] += 1
            for what, tab, v in (("node", T_NODE, en.node), ("element", T_ELEMENT, en.element)):
                if v is None:
                    continue
                if v == 0:
                    st["node activation entry %s id 0 (no activation)" % what] += 1
                elif v not in defined[tab]:
                    fails.append("%s: %s id %d not in the file" % (where, what, v))
                else:
                    st["node activation entry %s id in the file" % what] += 1
            for op, tick in en.events:
                evops[op] += 1
        for c in sprites:
            for t in c.info["textures"]:
                st["sprite texture id found in the file" if (0, t) in tex_ids else "sprite texture id not in the file"] += 1
            for fl, ti in c.info["records"]:
                if ti >= len(c.info["textures"]):
                    fails.append("%s: sprite at 0x%x frame texture index %d of %d" % (r.id, c.offset, ti, len(c.info["textures"])))
            if sum(1 for fl, _ in c.info["records"] if fl & 1) != c.info["logical"]:
                st["logical frame count != records with flag bit 0"] += 1
    out.write("efx: %d files, versions %s\n" % (len(files), dict(vers)))
    out.write("  chunk (class, type): %s\n" % dict(sorted(("0x%x/0x%x %s" % (a, b, TYPE_NAMES.get(b, "?")), v)
                                                         for (a, b), v in types.items())))
    out.write("  resource kinds: %s; texture formats: %s\n" % (
        dict(sorted(("0x%x %s" % (k, KIND_NAMES.get(k, "?")), v) for k, v in kinds.items())),
        dict(sorted(texfmt.items()))))
    for t in (T_NODE, T_ELEMENT, T_TRANSFORM):
        out.write("  %s kinds: %s\n" % (TYPE_NAMES[t], ", ".join("0x%x %d" % (k, v) for (tt, k), v in sorted(rkinds.items()) if tt == t)))
        out.write("    %s record bytes: %s\n" % (TYPE_NAMES[t], ", ".join("%s %d" % (k, rbytes[(t, k)]) for k in
                  ("curve descriptors", "fields", "no reader found", "past the relocator end"))))
    out.write("  timed event opcodes: %s\n" % ", ".join("%d %s x%d" % (k, EVENT_OPS.get(k, "not handled"), v)
                                                     for k, v in sorted(evops.items())))
    for k in sorted(st):
        out.write("  %s: %d\n" % (k, st[k]))
    out.write("  bytes: %s\n" % dict(sorted(cov.items())))
    names = candidate_names(fs)
    out.write("  files with a loader path candidate: %d of %d\n" % (sum(1 for r, _ in files if r.id in names), len(files)))
    out.write("failures: %d\n" % len(fails))
    for f in fails[:40]:
        out.write("FAIL %s\n" % f)
    return len(fails)


def texture_image(d, info):
    fmt = info["format"]
    hw = TEX_GX.get(fmt)
    if hw not in (1, 6):
        return None
    w, h = info["w"], info["h"]
    po, pn = info["palette"]
    pal = ffta2sprite.palette_rgb(d, po, pn // 2)
    to = info["texels"][0]
    img = bytearray(w * h * 4)
    for i in range(w * h):
        img[i * 4:i * 4 + 4] = ffta2sprite.texel_rgba(d[to + i], hw, pal, False)
    return w, h, bytes(img)


def write_pngs(fs, put):
    out = []
    for r, d in efx_refs(fs):
        e = EfxFile(d)
        for n, c in enumerate(e.chunks):
            if c.type == T_RESOURCE and c.kind == K_TEXTURE:
                im = texture_image(d, c.info)
                if im:
                    out.append(put("%s/tex_%03d_%d.png" % (r.id, c.key[2], n), ffta2sprite.png_rgba(*im)))
    return out


def main(argv=None):
    argv = sys.argv[1:] if argv is None else argv
    if not argv or argv[0] in ("-h", "--help"):
        print(__doc__)
        return 0
    rom, outdir, rest = ffta2sprite._args(argv[1:])
    if outdir == ffta2sprite.OUTDIR:
        outdir = OUTDIR
    fs = ffta2fs.open_rom(rom)
    cmd = argv[0]
    if cmd == "check":
        return 1 if check(fs) else 0
    if cmd == "list":
        names = candidate_names(fs)
        for r, d in efx_refs(fs):
            e = EfxFile(d)
            print("%-6s %7d bytes %4d chunks  %s" % (r.id, len(d), len(e.chunks), " ".join(names.get(r.id, [])[:4])))
        return 0
    if cmd == "info":
        d = fs.pc.entry_bytes(fs.pc.ref(rest[0]))
        e = EfxFile(d)
        for c in e.chunks:
            extra = ""
            if c.type == T_RESOURCE:
                extra = "key %s %s %s" % (c.key, KIND_NAMES.get(c.kind, "?"),
                                          dict((k, v) for k, v in c.info.items() if k not in ("records", "entries")))
            print("0x%06x %6d  0x%x %-16s %s" % (c.offset, c.length, c.type, TYPE_NAMES.get(c.type, "?"), extra))
        return 0
    if cmd == "frames":
        d = fs.pc.entry_bytes(fs.pc.ref(rest[0]))
        e = EfxFile(d)
        tex = dict((c.key[2], c.info) for c in e.chunks if c.type == T_RESOURCE and c.kind == K_TEXTURE)
        for c in e.chunks:
            if c.type != T_RESOURCE or c.kind != K_SPRITE:
                continue
            t = tex.get(c.info["textures"][0], {}) if c.info["textures"] else {}
            for i, f in enumerate(c.info["frames"]):
                if "w" not in t:
                    continue
                rect, anchor = frame_rect(f, t["w"], t["h"])
                print("sprite %d frame %d flags %d texture %d rect %s origin %s" % (
                    c.key[2], i, f["flags"], c.info["textures"][f["texture"]], rect, anchor))
        return 0
    if cmd == "records":
        d = fs.pc.entry_bytes(fs.pc.ref(rest[0]))
        for line in dump_records(EfxFile(d), "--curves" in rest):
            print(line)
        return 0
    if cmd == "png":
        def put(rel, data):
            p = os.path.join(outdir, rel)
            if not os.path.isdir(os.path.dirname(p)):
                os.makedirs(os.path.dirname(p))
            with open(p, "wb") as f:
                f.write(data)
            return rel
        print("%d PNGs under %s" % (len(write_pngs(fs, put)), outdir))
        return 0
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main())
