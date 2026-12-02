#!/usr/bin/env python3
"""Census of master/pc.bin: every stored file put into exactly one class
by its content, each class named with the kit loader that decodes that
format (port/kit/*.h, port/ui/*.h) or the reason no kit loader reads it.
Independent of any lookup log: the ROM is the only input.

    python3 tools/native/kit_rom_census.py [--rom ROM] [--list]

ROM: --rom, else $FFTA2_ROM, else <repo>/baserom.nds. Default output is a
table "class | files | kit" and a last line "kit_rom_census: N entries,
U unidentified, P classes"; --list prints one line per entry instead:
"ID SIZE CLASS PATH" (PATH "-" when no real path is resolved for it).
In the table form, unidentified entries are listed under the table with
their id, size and first 16 bytes in hex. Exit 1 when the classes do not partition the
entries (an entry in two classes, or counts that do not sum to the total).
Output holds no game text or bytes beyond those 16-byte prefixes.

How an entry gets its class:

  by content   a magic or a self-describing layout, checked with the repo's
               parsers: SDAT (header size = file size), EFX (ffta2efx.EfxFile
               reads every chunk to the end), DSL (ffta2dsl.DslFile with no
               gaps or tail), UI texture (ffta2sprite.ui_texture_fit, exact
               size), .ebn/.obn (ffta2obn.layout_kind), .sbn
               (scriptvm.looks_like_program), weather/backdrop streams
               (scene3denv.looks_like_stream), MapCtrl.bin ("MapCtrl ",
               ffta2map.MapCtrl, one record per MapData.dat entry),
               SubResPos.bin (four section lengths + 0x10 = file size),
               0 bytes. Real paths that resolve to these entries are only
               names for --list.
  by path      formats with no magic (.tex, .plt, menu_color.bin, node_gra,
               kakusi patches, route graphs, area lookup maps, SpriteFrame
               files, the font files, item icon banks, the unit anim table,
               the EfxAux keyframe files, idx/pak pairs): the paths the game
               builds, literals and formats with their real arguments
               (languages us/de/es/fr or 0-3, the areas and hidden nodes of
               sysdata tables 8 and 9, the arrow directions 1-8, ...),
               resolved through pc.idx as FileEntry_ResolvePackedPathInfo
               does, AND the bytes checked against the format's layout
               (exact sizes, cross-file counts). A path whose file fails the
               check claims nothing. A path that resolves nowhere or fails
               its check is reported on stderr.

Each class claims a set of entries; the sets must be disjoint. The few
entries two checks could both accept are settled by PRECEDENCE below, with
the reason. What no class claims is "unidentified".

Python 3.9+, stdlib only; imports tools/*.py and reads the ROM, writes
nothing.
"""

import os
import struct
import sys
from collections import OrderedDict

TOOLS = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, TOOLS)
import ffta2dsl  # noqa: E402
import ffta2efx  # noqa: E402
import ffta2font  # noqa: E402
import ffta2fs  # noqa: E402
import ffta2map  # noqa: E402
import ffta2obn  # noqa: E402
import ffta2sprite  # noqa: E402
import scene3denv  # noqa: E402
import scriptvm  # noqa: E402

LANGS = ffta2sprite.LANGS               # Language_GetResourceCode: us de es fr
LANG_INDICES = range(4)                 # Language_GetResourceIndex 0-3
UI_GX = ffta2sprite.UI_HW_FORMAT        # UiTexture_ResolveHardwareFormat: UI format -> GX format
GX_BPP = {1: 8, 2: 2, 3: 4, 4: 8, 6: 8}

# (key, label, kit loader or reason). Table order.
CLASSES = [
    ("uitex", "UI texture (menu/dst_bin, Weather_%02d_dst)",
     "kit_assets.h kit_texture_* (art.h art_ui_texture)"),
    ("tex", ".tex memory texture",
     "kit_assets.h kit_memtex, kit_worldmap_area"),
    ("plt", ".plt palette",
     "kit_assets.h kit_palette_file"),
    ("menucolor", "menu_color.bin",
     "kit_assets.h kit_menu_color"),
    ("cel", "SpriteFrame cel file",
     "kit_assets.h kit_cel"),
    ("nodegra", "node_gra.bin node pictures",
     "kit_assets.h kit_node_gra"),
    ("kakusi", "kakusi hidden-place patch",
     "kit_assets.h kit_worldmap_patch"),
    ("itemicon", "item icon bank (.pak texels, .bhd palettes)",
     "art.h art_item_icon (kit_assets.h kit_item_icon_count)"),
    ("lookup", "area lookup map",
     "kit_worldmap.h kit_worldmap_lookup, kit_worldmap_area_at"),
    ("graph", "route graph (World, ship_line, AREA)",
     "kit_worldmap.h kit_worldmap_graph"),
    ("ebn", ".ebn display node tree",
     "kit_display.h kit_ebn_open"),
    ("obn", ".obn display image file",
     "kit_display.h kit_obn_open"),
    ("subres", "SubResPos.bin sub-screen positions",
     "kit_nc.h kit_nc_subres_count, kit_nc_subres_value"),
    ("animtable", "NaUnitAnimTable.bin",
     "kit_sprite.h kit_sprite_set_count, kit_sprite_layer_mask"),
    ("mapctrl", "MapCtrl.bin",
     "kit_map.h kit_map_count, kit_map_record"),
    ("efx", "EFX effect resource",
     "kit_efx.h kit_efx_* (pictures only)"),
    ("font", "font files (menu/font)",
     "font.h font_load; UseMoji_table: text.h text_encode_ascii"),
    ("dsl", "DSL layout",
     "dsl.h dsl_open, dsl_parse"),
    ("pak_sprite", "idx/pak: UnitSst, UnitCg",
     "kit_sprite.h kit_sprite_* (sets, frames, animations)"),
    ("pak_map", "idx/pak: MapData, TexData, PlttData",
     "kit_map.h kit_map_record, kit_map_texture"),
    ("pak_nc", "idx/pak: nc_rom/<lang>/nc",
     "kit_nc.h kit_nc_palette/_character/_tilemap/_sprite, kit_nc_scene"),
    ("pak_curve", "idx/pak: icon_anim",
     "kit_nc.h kit_curve_key, kit_curve_eval"),
    ("pak_atl", "idx/pak: atl",
     "art.h art_unit_image (kit_assets.h kit_unit_*)"),
    ("pak_face", "idx/pak: face",
     "art.h art_face (kit_assets.h kit_face_count)"),
    ("pak_jd", "idx/pak: JD_message_%d",
     "text.h text_message"),
    ("pak_evmsg", "idx/pak: ev_msg%d",
     "kit_event_text.h kit_event_message"),
    ("pak_jh", "idx/pak: JH_* books",
     "kit_event_text.h kit_book_message"),
    ("pak_sysdata", "idx/pak: sysdata",
     "game-data container; kit reads tables 0, 1 (kit_sprite.h kit_sprite_unit) and 8, 9 (kit_assets.h world map)"),
    ("pak_entrydata", "idx/pak: entrydata",
     "excluded: game-data container (formations)"),
    ("pak_script", "idx/pak: ev_all, btscr_all",
     "excluded: event/battle script containers"),
    ("pak_sound", "idx/pak: sound/event midi, se",
     "excluded: audio (SDAT entries)"),
    ("sdat", "SDAT sound archive",
     "excluded: audio"),
    ("sbn", ".sbn script program",
     "excluded: ScriptVm programs"),
    ("env", "weather/backdrop command stream",
     "excluded: Scene3D environment commands"),
    ("efxaux", "EfxAux keyframe file",
     "excluded: effect keyframe tracks (EfxAux_ParseResource)"),
    ("empty", "empty (0 bytes)",
     "excluded: empty"),
]
CLASS_KEYS = [c[0] for c in CLASSES]

# (winner, loser): an entry exactly these two classes claim goes to the
# winner. main() fails on any other overlap.
PRECEDENCE = [
    # worldmap/AREA_04_BISGA.bin (357.2): the route graph layout holds with
    # 8 nodes = area 4's table-8 node range. scene3denv.looks_like_stream
    # also passes it, as a stream whose start and end offsets are both 8:
    # no command, every other byte after the end, and no map selects it.
    ("graph", "env"),
]


def u16(d, o):
    return struct.unpack_from("<H", d, o)[0]


def s16(d, o):
    return struct.unpack_from("<h", d, o)[0]


def u32(d, o):
    return struct.unpack_from("<I", d, o)[0]


def s32(d, o):
    return struct.unpack_from("<i", d, o)[0]


def fits(d, end):
    """The layout ends at END and the file is END bytes, or END rounded up
    to 4 (pc.bin sizes are stored in words, ffta2fs.PcArchive._bucket)."""
    return 0 <= len(d) - end < 4


# ------------------------------------------------------- content checks


def is_sdat(d):
    """NNS sound archive header: "SDAT", u32 file size at 8 (docs/formats/audio.md)."""
    return len(d) >= 16 and d[:4] == b"SDAT" and u32(d, 8) == len(d)


def is_efx(d):
    if d[:3] != b"EFX":
        return False
    try:
        ffta2efx.EfxFile(d)
    except (ffta2fs.FormatError, struct.error, IndexError):
        return False
    return True


def is_dsl(d):
    if d[:4] != b"DSL\0":
        return False
    try:
        return not ffta2dsl.DslFile(d).problems()
    except (ffta2fs.FormatError, struct.error, IndexError, UnicodeDecodeError):
        return False


def is_mapctrl(d, mapdata_count):
    """"MapCtrl " and ffta2map.MapCtrl with no error, one record per
    MapData.dat entry (MapResourceLoad.c:143-146 reads entry R for record R)."""
    if d[:8] != b"MapCtrl ":
        return False
    m = ffta2map.MapCtrl(d)
    return not m.errors and len(m.records) == mapdata_count


def subres_end(d):
    """SubResPos.bin: four u32 section lengths, sections from 0x10
    (MenuGraphics_LoadSubResourcePositions.c:24-56)."""
    if len(d) < 16:
        return None
    return 16 + sum(struct.unpack_from("<4I", d, 0))


# --------------------------------------------------------- layout checks


def tex_layout(d):
    """.tex (WorldMap_LoadAreaMap.c:7-16, :150-159; AuctionBidderRuntime.c:434-452):
    s16 w, s16 h, s8 UI format at 4, s16 palette bytes at 6, s32 palette
    offset from the texels at 8, texels at 0x10. Exact: the texels end
    where the palette starts and the palette ends the file."""
    if len(d) < 0x10:
        return False
    w, h, fmt, pal_bytes, pal_off = s16(d, 0), s16(d, 2), struct.unpack_from("<b", d, 4)[0], s16(d, 6), s32(d, 8)
    gx = UI_GX.get(fmt)
    if not gx or w <= 0 or h <= 0 or pal_bytes <= 0:
        return False
    return pal_off == w * h * GX_BPP[gx] // 8 and fits(d, 0x10 + pal_off + pal_bytes)


def palette_layout(d):
    """A raw BGR555 palette read whole (AuctionBidderRuntime.c:721-731,
    WorldMap_Init.c:166-218): u16 colours, nothing else. The layout says
    only "even, non-empty"; bit 15 (no colour channel) clear in every
    colour is a data property, checked as corroboration."""
    return len(d) >= 2 and len(d) % 2 == 0 and all(c < 0x8000 for c in struct.unpack("<%dH" % (len(d) // 2), d))


def node_gra_layout(d, nodes):
    """worldmap/node_gra.bin: one 0x810-byte record per table-9 node
    (WorldMap_LoadNodeGraTexture.c:8-13, :42-66), each a 32 x 48 .tex."""
    if not nodes or len(d) != 0x810 * nodes:
        return False
    return all(tex_layout(d[i:i + 0x810]) and s16(d, i) == 32 and s16(d, i + 2) == 48
               for i in range(0, len(d), 0x810))


def kakusi_layout(d):
    """worldmap/kakusi/node%03d.bin: s16 x, y, width (texel bytes), height,
    then height rows of width bytes (WorldMap_BlitNodeImages.c:3, :32-58)."""
    if len(d) < 8:
        return False
    w, h = s16(d, 4), s16(d, 6)
    return w > 0 and h > 0 and fits(d, 8 + w * h)


def lookup_layout(d):
    """Area lookup map (WorldMap_GetAreaAt.c:2-18, ov006
    WorldMapMiniRuntime.c:1475-1506): s16 w, h, split at 0, 2, 4; 16 + 16
    area ids at 8; 4-bit cells from 0x28, w * h of them."""
    if len(d) < 0x28:
        return False
    w, h = s16(d, 0), s16(d, 2)
    return w > 0 and h > 0 and fits(d, 0x28 + (w * h + 1) // 2)


def graph_layout(d, nodes=None):
    """Route graph (WorldMap_FindRoute.c:2-37, WorldMap_TravelWorldRoute.c:7-89,
    WorldMap_TravelAreaRoute.c:7-35): s32 N, s32 E, N {s16 x, y}, E {s16 a,
    b, first, last}, then route points {s16 x, y} to the end. Every edge's
    nodes below N, 0 <= first <= last < points, at most 32 points (the
    game's splinePointX/Y[32], include/world_map_state.h:216-217). NODES,
    when given, is the node count the file must have."""
    if len(d) < 8:
        return False
    n, e = s32(d, 0), s32(d, 4)
    pts = 8 + 4 * n + 8 * e
    if n <= 0 or e < 0 or pts > len(d) or (len(d) - pts) % 4:
        return False
    if nodes is not None and n != nodes:
        return False
    count = (len(d) - pts) // 4
    for i in range(e):
        a, b, first, last = struct.unpack_from("<4h", d, 8 + 4 * n + 8 * i)
        if not (0 <= a < n and 0 <= b < n and 0 <= first <= last < count and last - first < 32):
            return False
    return True


def cel_layout(d):
    """SpriteFrame file (SpriteFrame_QueueTextureUpload.c:7-9,
    SpriteFrame_QueuePaletteUpload.c:7-9, SpriteFrame_GetLayoutData.c,
    SpriteFrame_InitRuntime.c:10-15, SpriteFrame_DrawTransformed.c:3-101):
    u16 texel, texel size, palette, palette size, layout offsets (16-byte
    blocks), s16 count at 0xc, s16 kind 0-2 at 0xe; COUNT {u16 id, u16
    record offset}; records {s32 quads, u16 texel block, u16, quads {s16 x,
    y, w, h}}, every quad's texels inside the texel block."""
    if len(d) < 0x10:
        return False
    tex, tsz, pal, psz, lay = [16 * u16(d, o) for o in (0, 2, 4, 6, 8)]
    count, kind = s16(d, 0xc), s16(d, 0xe)
    if count <= 0 or not 0 <= kind <= 2 or tex + tsz > len(d) or pal + psz > len(d) or lay + 4 * count > len(d):
        return False
    for i in range(count):
        rec = lay + u16(d, lay + 4 * i + 2)
        if rec + 8 > len(d):
            return False
        quads = s32(d, rec)
        if not 1 <= quads <= 256 or rec + 8 + 8 * quads > len(d):
            return False
        at = tex + 16 * u16(d, rec + 4)
        for q in range(quads):
            w, h = s16(d, rec + 8 + 8 * q + 4), s16(d, rec + 8 + 8 * q + 6)
            if w <= 0 or h <= 0:
                return False
            at += w * h
        if at > tex + tsz:
            return False
    return True


def anim_table_layout(d):
    """char/NaUnitAnimTable.bin: u16 decoded size, LZ8 at 4 that decodes to
    exactly that size, rows of a whole stride (ffta2sprite.AnimTable)."""
    try:
        ffta2sprite.AnimTable(d)
    except (ffta2fs.FormatError, struct.error, IndexError):
        return False
    return True


def efxaux_layout(d):
    """EfxAux_ParseResource.c:43-107 walked to the end: u8 colour entries,
    each a colour curve (4 scalar tracks) + u8; u8 playback entries, each
    two vector curves (3 tracks each), a scalar track, a colour curve, u8;
    u8 resource codes. A track: u16, u8 count, count x 8 bytes
    (EfxAux_ReadScalarTrack.c, EfxAux_ReadVectorComponentTrack.c)."""
    p = [0]

    def byte():
        if p[0] >= len(d):
            raise IndexError
        p[0] += 1
        return d[p[0] - 1]

    def tracks(k):
        for _ in range(k):
            if p[0] + 3 > len(d):
                raise IndexError
            p[0] += 3 + 8 * d[p[0] + 2]
    try:
        for _ in range(byte()):
            tracks(4)
            byte()
        for _ in range(byte()):
            tracks(3 + 3 + 1 + 4)
            byte()
        p[0] += byte()
    except IndexError:
        return False
    return fits(d, p[0])


# ------------------------------------------------------------- census


class Census(object):
    def __init__(self, fs):
        self.fs = fs
        self.entries = fs.pc.entries()
        self.data = OrderedDict((e.id, fs.pc.entry_bytes(e)) for e in self.entries)
        self.claims = dict((k, OrderedDict()) for k in CLASS_KEYS)   # class -> {id: path or None}
        self.misses = []                                              # (class, path, why)

    def res(self, path):
        r = self.fs.pc.resolve(path)
        return r.id if r is not None else None

    def claim(self, cls, i, path=None):
        cur = self.claims[cls].get(i)
        if cur is None:
            self.claims[cls][i] = path
        elif path is not None and path != cur:
            # two real paths of one class on one entry: a hash collision, not two files
            self.misses.append((cls, path, "lands on %s, already %s" % (i, cur)))

    def by_path(self, cls, path, check):
        """Claim PATH's entry for CLS when CHECK(bytes) holds."""
        i = self.res(path)
        if i is None:
            self.misses.append((cls, path, "resolves to no file"))
            return None
        if not check(self.data[i]):
            self.misses.append((cls, path, "entry %s fails the %s layout" % (i, cls)))
            return None
        self.claim(cls, i, path)
        return i

    def name(self, cls, path):
        """PATH for the --list column when it resolves to an entry CLS
        already claims by content (a name, not a claim)."""
        i = self.res(path)
        if i is not None and i in self.claims[cls] and self.claims[cls][i] is None:
            self.claims[cls][i] = path

    # ---- content

    def content(self):
        mapdata = self.fs.pak("map/rom/MapData.idx", "map/rom/MapData.dat").count()
        for i, d in self.data.items():
            if not d:
                self.claim("empty", i)
            if is_sdat(d):
                self.claim("sdat", i)
            if is_efx(d):
                self.claim("efx", i)
            if is_dsl(d):
                self.claim("dsl", i)
            if ffta2sprite.ui_texture_fit(d) is not None:
                self.claim("uitex", i)
            k = ffta2obn.layout_kind(d)
            if k:
                self.claim(k, i)
            if scriptvm.looks_like_program(d):
                self.claim("sbn", i)
            if scene3denv.looks_like_stream(d):
                self.claim("env", i)
            if is_mapctrl(d, mapdata):
                self.claim("mapctrl", i)
            end = subres_end(d)
            if end is not None and end > 16 and fits(d, end):
                self.claim("subres", i)

    def content_names(self):
        """Real paths for entries the content checks claimed."""
        f = self.fs
        # MapCtrl.bin: gMapCtrlAsyncPath (MapResourceLoad.c:384-385)
        self.name("mapctrl", "map/rom/MapCtrl.bin")
        # SubResPos.bin: gMenuNcPakPathFmt family with the language code
        for lang in LANGS:
            self.name("subres", "menu/nc_rom/%s/SubResPos.bin" % lang)
        # UI textures: shared names from the code, the DSL texture tables and
        # the staff roll (menu/dst_bin/NAME_dst.bin), the 20 localized names
        # in every language (menu/dst_bin/LANG/NAME_dst.bin;
        # UiTexture_GetOrLoad.c:24-29)
        local = ffta2sprite.dst_local_names(f)
        shared = set(n for _, n in ffta2sprite.code_texture_names(f))
        for name, refs in ffta2dsl.dsl_names(f):
            for r in refs:
                shared.update(ffta2dsl.DslFile(f.pc.entry_bytes(r)).texture_names)
            for lang in LANGS:
                self.name("dsl", ffta2dsl.DSL_FMT % (lang, name))
        # StaffRoll_WindowProc loads sroll_001..052 (gStaffRollTextureNameFormat;
        # ov015 StaffRollWindowRuntime.c:158-166, :204-206)
        shared.update("sroll_%03d" % k for k in range(1, 53))
        for n in local:
            for lang in LANGS:
                self.name("uitex", ffta2sprite.DST_LOCAL_FMT % (lang, n))
        for n in sorted(shared - set(local)):
            self.name("uitex", ffta2sprite.DST_SHARED_FMT % n)
        # .ebn/.obn the code names (ffta2obn.named_files: path formats and
        # name table in ARM9, four language codes)
        named, _ = ffta2obn.named_files(f)
        for path, kind, _, _, _ in named:
            self.name(kind, path)
        # weather/backdrop streams a map's BACK section selects, and the
        # weather textures their op 1 loads (gWeatherDstFileNameFmt,
        # Scene3D_ExecuteEnvironmentCommand.c:106)
        streams, _ = scene3denv.streams(f)
        lens = scene3denv.lengths()
        for path, ev, ref, d, maps in streams:
            if ev != "map":
                continue
            self.name("env", path)
            for _, op, raw in scene3denv.Stream(d, path).sweep(lens).cmds:
                if op == 1:
                    self.name("uitex", "map/background/Weather_%02d_dst.bin" % raw[1])
        # .sbn programs with an exact name (ROM strings, op-53 strings,
        # the auction resource; scriptvm.programs)
        for p in scriptvm.programs():
            if p.get("evidence") == "exact" and isinstance(p["slot"], str) and not p["slot"].startswith("btscr"):
                self.name("sbn", p["name"])
        # EFX literals and per-language files (kit_efx.h loader kinds 0, 4, 6, 7)
        self.name("efx", "effect/common/c_all.efx")
        self.name("efx", "effect/common/c_all_title.efx")
        for lang in LANGS:
            self.name("efx", "effect/common/%s/c_all_worldmap.efx" % lang)
            self.name("efx", "effect/common/%s/c_all_auction.efx" % lang)
        # sound/common/%s.sdat with its four names (CommonSoundArchivePaths.c)
        for n in ("menu_common", "battle_common", "menu_ext", "menu_hensei"):
            self.name("sdat", "sound/common/%s.sdat" % n)

    # ---- idx/pak pairs

    def paks(self):
        """idx/pak pairs the loaders pass together (docs/formats/archive.md
        "idx + pak" table), with real arguments, claimed when the idx's
        records tile the pak exactly (ffta2fs.PakIndex.problems)."""
        pairs = [
            ("pak_sprite", "char/rom/rom_idx/UnitSst.rom_idx", "char/rom/pak/UnitSst.pak"),
            ("pak_sprite", "char/rom/rom_idx/UnitCg.rom_idx", "char/rom/pak/UnitCg.pak"),
            ("pak_script", "event/rom/ev_all_rom.idx", "event/rom/ev_all.pak"),
            ("pak_script", "event/rom/btscr_all_rom.idx", "event/rom/btscr_all.pak"),
            ("pak_map", "map/rom/MapData.idx", "map/rom/MapData.dat"),
            ("pak_map", "map/rom/TexData.idx", "map/rom/TexData.dat"),
            ("pak_map", "map/rom/PlttData.idx", "map/rom/PlttData.dat"),
            ("pak_atl", "menu/atl_rom/atl_rom.idx", "menu/atl_rom/atl.pak"),
            ("pak_face", "menu/face_rom/face_rom.idx", "menu/face_rom/face.pak"),
            ("pak_curve", "menu/icon_rom/icon_anim_rom.idx", "menu/icon_rom/icon_anim.pak"),
            ("pak_sound", "sound/event/event_midi_rom.idx", "sound/event/event_midi.pak"),
            ("pak_sound", "sound/event/event_se_rom.idx", "sound/event/event_se.pak"),
            ("pak_entrydata", "system/rom/entrydata_rom.idx", "system/rom/entrydata.pak"),
            ("pak_sysdata", "system/rom/sysdata_rom.idx", "system/rom/sysdata.pak"),
        ]
        for lang in LANGS:   # gMenuNcPakPathFmt
            pairs.append(("pak_nc", "menu/nc_rom/%s/nc_rom.idx" % lang, "menu/nc_rom/%s/nc.pak" % lang))
        for n in LANG_INDICES:   # Language_GetResourceIndex
            pairs.append(("pak_evmsg", "event/rom/ev_msg%d_rom.idx" % n, "event/rom/ev_msg%d.pak" % n))
            pairs.append(("pak_jd", "system/rom/JD_message_rom_%d.idx" % n, "system/rom/JD_message_%d.pak" % n))
            for book in ("JH_questtext", "JH_uwasatext", "JH_freepapermes"):
                pairs.append(("pak_jh", "system/rom/%s_rom_%d.idx" % (book, n), "system/rom/%s_%d.pak" % (book, n)))
        for cls, ip, pp in pairs:
            ii, pi = self.res(ip), self.res(pp)
            if ii is None or pi is None:
                self.misses.append((cls, ip if ii is None else pp, "resolves to no file"))
                continue
            try:
                problems = ffta2fs.PakIndex(self.data[ii]).problems(len(self.data[pi]))
            except ffta2fs.FormatError as ex:
                problems = [str(ex)]
            if problems:
                self.misses.append((cls, ip, "records do not tile %s" % pp))
                continue
            if cls == "pak_sound" and not self.sound_entries(ip, pp):
                self.misses.append((cls, pp, "an entry is not an SDAT"))
                continue
            self.claim(cls, ii, ip)
            self.claim(cls, pi, pp)

    def sound_entries(self, ip, pp):
        """Every entry with bytes is an SDAT (docs/formats/audio.md "Sound archives")."""
        pak = self.fs.pak(ip, pp)
        for c in range(pak.count()):
            if pak.entry(c).type >= 5:
                continue
            b = pak.read(c)
            if b and not is_sdat(b):
                return False
        return True

    def sysdata(self, table):
        return self.fs.pak("system/rom/sysdata_rom.idx", "system/rom/sysdata.pak").read(table)

    # ---- path-identified formats

    def by_paths(self):
        t8, t9 = self.sysdata(8), self.sysdata(9)
        nodes = len(t9) // 0x18                       # table 9: 0x18-byte node records
        areas = [(t8[8 * a + 1], t8[8 * a + 2]) for a in range(len(t8) // 8)]   # table 8: first, last node

        # .tex: gWorldMapTexturePathFmt for areas 1-20 (WorldMap_LoadAreaMap.c:120),
        # gWorldMapAirLine1/2TexturePath (ov003 WorldMap_Init.c:176-178), the
        # auction's gAuctionResourceFileNames: 6, 7 localized, the rest shared,
        # 2 is AuctionMain.sbn (ov004 AuctionBidderRuntime.c:414-423, :945-963)
        for a in range(1, 21):
            self.by_path("tex", "worldmap/%02d.tex" % a, tex_layout)
        for k in (1, 2):
            self.by_path("tex", "worldmap/Air_Line_%d.tex" % k, tex_layout)
        for n in ("Auc_Tip.tex", "Auc_Tip_2.tex", "Auc_pointsign.tex", "Auc_figure.tex",
                  "Auc_bet_timingGauge_bar.tex"):
            self.by_path("tex", "auction/%s" % n, tex_layout)
        for lang in LANGS:
            for n in ("Auc_nextpoint_indication.tex", "Auc_nextpoint_indication_2.tex"):
                self.by_path("tex", "auction/%s/%s" % (lang, n), tex_layout)

        # .plt: ov003 WorldMap_Init.c:166-170 (WorldMapResourceNames.c:49-53),
        # ov004 AuctionBidderRuntime.c:1031-1035, gItemIconPalettePath
        # (UiMenuColorAndItemIconPaths.c:18; its banks are checked with the .bhd below)
        for p in ("worldmap/s_select.plt", "worldmap/s_01.plt", "worldmap/s_loca.plt",
                  "worldmap/Wolrd_back.plt", "worldmap/Wolrd_back_2.plt", "auction/ss_not_rule.plt",
                  "auction/ss_not_rule_sel.plt", "auction/ss_rule.plt", "auction/ss_rule_sel.plt",
                  "auction/gauge_pal.plt", "menu/icon_rom/itemicon.plt"):
            self.by_path("plt", p, palette_layout)

        # menu_color.bin: gMenuColorPath (UiMenuColorAndItemIconPaths.c:11); the
        # colour indices the DSL image elements name must fall inside it
        # (UiColor_Get.c:3-7)
        top = self.dsl_colour_max()
        self.by_path("menucolor", "menu/dst_bin/menu_color.bin",
                     lambda d: palette_layout(d) and top < len(d) // 2)

        # SpriteFrame: gBattleNaDirCursorPath (BattleDirectionCursorResourcePath.c:4),
        # gBattleArrowCardPath and arrow%2.2d with direction + 1 = 1..8
        # (BattleVisualArrowResourcePaths.c:4-5, BattleVisual_LoadArrowFrame.c:34-37),
        # na_bin_dropitem (DropItemRendererResourcePath.c:4), gNaXLShadowPath,
        # gNaShadowPath, gNaSplashPath (UnitActorShadowAndSplashResourcePaths.c:6-9)
        cels = ["battle/nadircursor.bin", "battle/arrow_card/card.bin", "battle/na_bin_dropitem.bin",
                "char/NaSplash.bin", "char/NaShadow.bin", "char/NaXLShadow.bin"]
        cels += ["battle/arrow_card/arrow%02d.bin" % k for k in range(1, 9)]
        for p in cels:
            self.by_path("cel", p, cel_layout)

        # node_gra.bin: gWorldMapNodeGraPath (WorldMapResourceNames.c:63), one
        # record per table-9 node
        self.by_path("nodegra", "worldmap/node_gra.bin", lambda d: node_gra_layout(d, nodes))

        # kakusi: gWorldMapKakusiNodePathFmt (WorldMapResourceNames.c:60) for the
        # nodes with table 9 byte 0x12 set (WorldMap_BlitNodeImages.c:23)
        for node in range(nodes):
            if t9[0x18 * node + 0x12]:
                self.by_path("kakusi", "worldmap/kakusi/node%03d.bin" % node, kakusi_layout)

        # item icon banks: gItemIconPakAllocPathFmt with banks 0-2 and
        # gItemIconBhd00Path..02 (UiMenuColorAndItemIconPaths.c:12-17;
        # ItemIconBankLoads.c:153-160): 0x80 texel bytes per icon; the .bhd has
        # u16 icon count at 0 and a palette nibble per icon from 4, each
        # nibble's palette (& 3, art.c art_item_icon) inside itemicon.plt
        plt = self.res("menu/icon_rom/itemicon.plt")
        banks = len(self.data[plt]) // 0x20 if plt in self.claims["plt"] else 0
        for b in range(3):
            pp, bp = "menu/icon_rom/itemicon%02d.pak" % b, "menu/icon_rom/itemicon%02d.bhd" % b
            pi, bi = self.res(pp), self.res(bp)
            if pi is None or bi is None:
                self.misses.append(("itemicon", pp if pi is None else bp, "resolves to no file"))
                continue
            pd, bd = self.data[pi], self.data[bi]
            icons = len(pd) // 0x80
            ok = (icons > 0 and len(pd) == 0x80 * icons and len(bd) >= 4 and u16(bd, 0) == icons and
                  fits(bd, 4 + (icons + 1) // 2) and
                  all(((bd[4 + k // 2] >> (4 * (k & 1))) & 3) < banks for k in range(icons)))
            if not ok:
                self.misses.append(("itemicon", pp, "pak/bhd/plt counts disagree"))
                continue
            self.claim("itemicon", pi, pp)
            self.claim("itemicon", bi, bp)

        # area lookup maps: gWorldMapWorldMiniPath (WorldMapResourceNames.c:54),
        # ov006 WorldMapMiniRuntime.c:65
        self.by_path("lookup", "worldmap/world_mini.bin", lookup_layout)
        self.by_path("lookup", "worldmap/mini_world_mini.bin", lookup_layout)

        # route graphs: gWorldMapWorldPath, gWorldMapShipLinePath
        # (WorldMapResourceNames.c:55-56); gWorldMapAreaPathFmt (:62) with
        # area 1-20 and gWorldMapAreaFileNames[area] (WorldMap_LoadAreaMap.c:127,
        # :385-407; WorldMapAreaFileSuffixes.c), node count = the area's
        # table-8 node range (:133-135)
        self.by_path("graph", "worldmap/World.bin", graph_layout)
        self.by_path("graph", "worldmap/ship_line.bin", graph_layout)
        names = ["NONE", "TARGO", "KAMOA", "BATISTO", "BISGA", "GRASS", "ALDANA", "SEDRY", "GARELIA",
                 "MORLABELLA", "FROGIS", "TRAMEDINO", "NAZAN", "AISEN", "SANDALSA", "LUPI", "DELGANTUA",
                 "GOGUE", "CUSILI", "NEZLO", "ZELEIA"]
        for a in range(1, 21):
            first, last = areas[a]
            self.by_path("graph", "worldmap/AREA_%02d_%s.bin" % (a, names[a]),
                         lambda d, n=last - first + 1: graph_layout(d, n))

        # gNaUnitAnimTablePath (BattleContextResourcePaths.c:10, SpriteResourceArchivePaths.c:12)
        self.by_path("animtable", "char/NaUnitAnimTable.bin", anim_table_layout)

        # font: TextFontResourcePaths.c:9-12 (docs/formats/font.md)
        img = self.by_path("font", "menu/font/UseMoji_image.bin", self.glyph_layout)
        glyphs = ffta2font.GlyphImages(self.data[img]).glyphs if img else []
        widest = max([g.width_index for g in glyphs] or [-1])
        # FontWidthTable.bin: width at index + 2 (MsgGroupEventMessageRuntime.c:510)
        self.by_path("font", "menu/font/FontWidthTable.bin", lambda d: glyphs and widest + 2 < len(d))
        # fontpalette.bin: u8 count, count x 16 BGR555 (Text_InitFontResources.c:44-55)
        self.by_path("font", "menu/font/fontpalette.bin",
                     lambda d: len(d) > 1 and d[0] and fits(d, 1 + 32 * d[0]))
        # UseMoji_table.bin: UTF-8 with a BOM, one character per glyph (font.md)
        self.by_path("font", "menu/font/UseMoji_table.bin", lambda d: self.char_table(d, len(glyphs)))

        # EfxAux: gCommonCTrapPath, gCommonCKirariPath (EfxCommonAuxiliaryResourcePaths.c:5-7)
        self.by_path("efxaux", "effect/common/c_trap.bin", efxaux_layout)
        self.by_path("efxaux", "effect/common/c_kirari.bin", efxaux_layout)

    @staticmethod
    def glyph_layout(d):
        try:
            return bool(ffta2font.GlyphImages(d).glyphs)
        except (ffta2fs.FormatError, struct.error, IndexError):
            return False

    @staticmethod
    def char_table(d, glyphs):
        if not glyphs or d[:3] != b"\xef\xbb\xbf":
            return False
        try:
            return len(d[3:].rstrip(b"\0").decode("utf-8")) == glyphs
        except UnicodeDecodeError:
            return False

    def dsl_colour_max(self):
        top = -1
        for i in self.claims["dsl"]:
            for lay in ffta2dsl.DslFile(self.data[i]).order:
                for e in lay.elements:
                    if e.kind == 2:
                        top = max(top, e.color1, e.color2)
        return top

    # ---- result

    def classes(self):
        """{id: class} and the overlaps PRECEDENCE does not settle."""
        owner, clash = {}, []
        for cls in CLASS_KEYS:
            for i in self.claims[cls]:
                owner.setdefault(i, []).append(cls)
        out = {}
        for i, cl in owner.items():
            if len(cl) > 1:
                pick = [w for w, l in PRECEDENCE if set(cl) == set((w, l))]
                if not pick:
                    clash.append((i, cl))
                    continue
                cl = pick
            out[i] = cl[0]
        return out, clash


def main(argv):
    args, rom, listing = argv[1:], None, False
    while args:
        a = args.pop(0)
        if a == "--rom" and args:
            rom = args.pop(0)
        elif a == "--list":
            listing = True
        else:
            sys.stderr.write(__doc__)
            return 2
    rom = rom or os.environ.get("FFTA2_ROM") or ffta2fs.DEFAULT_ROM
    os.environ["FFTA2_ROM"] = rom   # scriptvm.programs opens the ROM itself, from $FFTA2_ROM
    fs = ffta2fs.open_rom(rom)
    c = Census(fs)
    c.content()
    c.paks()
    c.by_paths()
    c.content_names()
    owner, clash = c.classes()
    for cls, path, why in c.misses:
        sys.stderr.write("kit_rom_census: %s: %s %s\n" % (cls, path, why))
    for i, cl in clash:
        sys.stderr.write("kit_rom_census: %s claimed by %s\n" % (i, ", ".join(cl)))

    total = len(c.entries)
    counts = OrderedDict((k, 0) for k in CLASS_KEYS)
    unidentified = []
    for e in c.entries:
        cls = owner.get(e.id)
        if cls is None:
            if not any(e.id == i for i, _ in clash):
                unidentified.append(e.id)
        else:
            counts[cls] += 1
    if listing:
        for e in c.entries:
            cls = owner.get(e.id)
            path = c.claims[cls].get(e.id) if cls else None
            print("%-7s %8d  %-14s %s" % (e.id, len(c.data[e.id]), cls or ("conflict" if e.id not in unidentified
                                                                             else "unidentified"), path or "-"))
    else:
        label_w = max(len(lab) for _, lab, _ in CLASSES)
        print("%-*s | %5s | %s" % (label_w, "class", "files", "kit"))
        for k, lab, kit in CLASSES:
            if counts[k]:
                print("%-*s | %5d | %s" % (label_w, lab, counts[k], kit))
        print("%-*s | %5d | %s" % (label_w, "unidentified", len(unidentified), "-"))
        for i in unidentified:
            d = c.data[i]
            print("  unidentified %-7s %8d  %s" % (i, len(d), d[:16].hex()))
        used = sum(1 for v in counts.values() if v)
        print("kit_rom_census: %d entries, %d unidentified, %d classes" % (total, len(unidentified), used))
    summed = sum(counts.values()) + len(unidentified)
    if clash or summed != total:
        sys.stderr.write("kit_rom_census: classes hold %d of %d entries, %d in two classes\n"
                         % (summed, total, len(clash)))
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
