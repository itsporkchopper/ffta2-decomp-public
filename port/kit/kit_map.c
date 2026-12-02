/* Battle map textures (kit_map.h). The reads follow tools/ffta2map.py
 * (MapCtrl, MapFile.parse, texel_rgba) and the C cited in the header;
 * sources are src/main. */
#include "kit_map.h"

#include <stdlib.h>
#include <string.h>

#include "kit.h"
#include "romfs.h"

static unsigned int rd16(const unsigned char *p) { return p[0] | p[1] << 8; }
static unsigned int rd32(const unsigned char *p) { return p[0] | p[1] << 8 | p[2] << 16 | (unsigned int)p[3] << 24; }

/* Paths: gMapCtrlAsyncPath and the three idx/pak pairs (MapResourceLoad.c:82,
 * :103-109, :130, :149-151, :173; archive.md "idx + pak"). */
static const char ctrl_path[] = "map/rom/MapCtrl.bin";
static const char tex_idx[] = "map/rom/TexData.idx", tex_pak[] = "map/rom/TexData.dat";
static const char pal_idx[] = "map/rom/PlttData.idx", pal_pak[] = "map/rom/PlttData.dat";
static const char map_idx[] = "map/rom/MapData.idx", map_pak[] = "map/rom/MapData.dat";

enum { CTRL_FIRST = 0x14, CTRL_RECORD = 0x14, QUAD = 0x3c, TEX_DESC = 12, PAL_DESC = 4 };
enum { PRTS, PANL, TEX, PLTT, ANIM, BACK, CLIP, SECTIONS };

/* gMapResourceSectionTags (0x0211cba8; map.md:92-97, :338). */
static const char tags[SECTIONS][4] = {{'P', 'R', 'T', 'S'}, {'P', 'A', 'N', 'L'}, {'T', 'E', 'X', ' '},
                                       {'P', 'L', 'T', 'T'}, {'A', 'N', 'I', 'M'}, {'B', 'A', 'C', 'K'},
                                       {'C', 'L', 'I', 'P'}};

/* ------------------------------------------------------- MapCtrl.bin */

int kit_map_ctrl_count(const unsigned char *ctrl, unsigned int size)
{
    if (!ctrl || size < CTRL_FIRST)
        return -1;
    unsigned int n = ctrl[0x11];   /* MapResourceLoad.c:347 */
    if ((unsigned long long)CTRL_FIRST + (unsigned long long)CTRL_RECORD * n > size)
        return -1;
    return (int)n;
}

int kit_map_ctrl_record(const unsigned char *ctrl, unsigned int size, int rec, KitMapRecord *out)
{
    if (out)
        memset(out, 0, sizeof *out);
    int n = kit_map_ctrl_count(ctrl, size);
    if (!out || n < 0 || rec < 0 || rec >= n)
        return -1;
    int tex = 0, pal = 0;
    for (int i = 0; i < rec; i++) {
        const unsigned char *r = ctrl + CTRL_FIRST + CTRL_RECORD * i;
        tex += r[2], pal += r[3];   /* MapResourceLoad.c:138-146, :162-170 */
    }
    const unsigned char *r = ctrl + CTRL_FIRST + CTRL_RECORD * rec;
    out->map_id = (int)rd16(r);
    out->texture_entries = r[2];
    out->palette_entries = r[3];
    out->texture_bytes = rd32(r + 4);
    out->palette_bytes = (int)rd16(r + 8);
    out->texdata_entry = tex;
    out->plttdata_entry = pal;
    out->variants = r[3] ? r[3] : 1;
    out->textures = out->palettes = -1;
    return 0;
}

/* ------------------------------------------------------ MapData file */

typedef struct {
    const unsigned char *at[SECTIONS];
    unsigned int size[SECTIONS];
} Sections;

/* The section walk (Map_InitializeResourceSectionsAndAnimations.c:30-45)
 * and the bounds of the three tables read here. */
static int walk(const unsigned char *d, unsigned int size, Sections *s)
{
    memset(s, 0, sizeof *s);
    if (!d || size < 0x12)
        return -1;
    unsigned long long cur = d[0x10];
    for (int i = 0; i < d[0x11]; i++) {
        if (cur + 8 > size)
            return -1;
        unsigned long long n = rd32(d + cur + 4);
        if (n < 8 || cur + n > size)
            return -1;
        for (int k = 0; k < SECTIONS; k++)
            if (memcmp(d + cur, tags[k], 4) == 0)
                s->at[k] = d + cur, s->size[k] = (unsigned int)n;
        cur += n;
    }
    /* PRTS: u16 count at +8, quads from +0xc; TEX: u8 count at +8,
     * descriptors from +0x10; PLTT the same with 4-byte descriptors
     * (map.md "PRTS", "TEX", "PLTT") */
    if (s->at[PRTS] && (s->size[PRTS] < 0xc || 0xcull + (unsigned long long)QUAD * rd16(s->at[PRTS] + 8) > s->size[PRTS]))
        return -1;
    if (s->at[TEX] && (s->size[TEX] < 0x10 || 0x10ull + (unsigned long long)TEX_DESC * s->at[TEX][8] > s->size[TEX]))
        return -1;
    if (s->at[PLTT] && (s->size[PLTT] < 0x10 || 0x10ull + (unsigned long long)PAL_DESC * s->at[PLTT][8] > s->size[PLTT]))
        return -1;
    return 0;
}

int kit_map_data_textures(const unsigned char *mapdata, unsigned int size)
{
    Sections s;
    if (walk(mapdata, size, &s) != 0)
        return -1;
    return s.at[TEX] ? s.at[TEX][8] : 0;
}

int kit_map_data_palettes(const unsigned char *mapdata, unsigned int size)
{
    Sections s;
    if (walk(mapdata, size, &s) != 0)
        return -1;
    return s.at[PLTT] ? s.at[PLTT][8] : 0;
}

/* MapTextureGeometry.c:17-41: the code of the lowest set bit of V >> 3
 * within 8 tries, 0 when none; the size is 8 << code. */
static int texels_of(unsigned int v)
{
    v >>= 3;
    for (int i = 0; i < 8; i++, v >>= 1)
        if (v & 1)
            return 8 << i;
    return 8;
}

/* Bits a texel of each format (GBATEK); 0 where rows are not counted. */
static int bits_of(int format)
{
    static const int bits[8] = {0, 8, 2, 4, 8, 0, 8, 16};
    return format >= 0 && format < 8 ? bits[format] : 0;
}

static int colors_of(int format)
{
    static const int colors[8] = {0, 32, 4, 16, 256, 0, 8, 0};
    return format >= 0 && format < 8 ? colors[format] : 0;
}

/* Rows of a W x H texture in FORMAT at OFFSET the upload of BYTES fills. */
static int rows_of(int format, int w, int h, unsigned int offset, unsigned int bytes)
{
    unsigned long long start = offset & ~7u, bits = (unsigned long long)bits_of(format);
    if (!bits || w <= 0 || h <= 0 || start >= bytes)
        return 0;
    unsigned long long rows = (bytes - start) * 8 / (bits * (unsigned long long)w);
    return rows < (unsigned long long)h ? (int)rows : h;
}

int kit_map_data_texture(const unsigned char *mapdata, unsigned int size, int tex, unsigned int texture_bytes,
                         KitMapTexture *out)
{
    if (out)
        memset(out, 0, sizeof *out);
    Sections s;
    if (!out || walk(mapdata, size, &s) != 0 || !s.at[TEX] || tex < 0 || tex >= s.at[TEX][8])
        return -1;
    const unsigned char *d = s.at[TEX] + 0x10 + TEX_DESC * tex;
    out->width = texels_of(rd16(d));
    out->height = texels_of(rd16(d + 2));
    out->format = d[4];
    out->offset = rd32(d + 8);
    out->rows = rows_of(out->format, out->width, out->height, out->offset, texture_bytes);
    out->colors = colors_of(out->format);
    out->transparent0 = out->format == 4;
    out->palette = -1;
    if (s.at[PRTS]) {
        int n = (int)rd16(s.at[PRTS] + 8);
        for (int i = 0; i < n; i++) {
            const unsigned char *q = s.at[PRTS] + 0xc + QUAD * i;
            if (q[0x32] == tex) {
                out->palette = q[0x33];
                break;
            }
        }
    }
    return 0;
}

static int palette_start(int format, int offset)
{
    /* PLTT_BASE: (0x2e00 + offset) >> 4, >> 3 for format 2 (MapTextureGeometry.c:70-72) */
    unsigned int shift = format == 2 ? 3 : 4, base = 0x2e00u + (unsigned int)offset;
    return (int)((base >> shift << shift) - 0x2e00u);
}

int kit_map_data_palette(const unsigned char *mapdata, unsigned int size, int pal, KitMapPalette *out)
{
    if (out)
        memset(out, 0, sizeof *out);
    Sections s;
    if (!out || walk(mapdata, size, &s) != 0 || !s.at[PLTT] || pal < 0 || pal >= s.at[PLTT][8])
        return -1;
    const unsigned char *d = s.at[PLTT] + 0x10 + PAL_DESC * pal;
    out->format = d[0];
    out->offset = (int)rd16(d + 2);
    out->start = palette_start(out->format, out->offset);
    return 0;
}

/* ------------------------------------------------------------- decode */

static unsigned int premultiply(unsigned int rgb, unsigned int a)
{
    unsigned int r = rgb & 255, g = (rgb >> 8) & 255, b = (rgb >> 16) & 255;
    return UI_RGBA((r * a + 127) / 255, (g * a + 127) / 255, (b * a + 127) / 255, a);
}

int kit_map_decode(const KitMapTexture *t, const KitMapPalette *p, const unsigned char *texels,
                   unsigned int texel_bytes, const unsigned char *palette, unsigned int palette_bytes,
                   KitBitmap *out)
{
    if (out)
        *out = (KitBitmap){{0, 0, NULL}, NULL};
    if (!t || !p || !texels || !palette || !out)
        return -1;
    int format = t->format;
    if (format != 1 && format != 4 && format != 6)
        return -1;
    if (t->width < 8 || t->width > 1024 || t->height < 8 || t->height > 1024 || p->offset < 0 || p->offset > 0xffff)
        return -1;
    int rows = rows_of(format, t->width, t->height, t->offset, texel_bytes);
    int colors = colors_of(format), start = palette_start(p->format, p->offset);
    if (rows <= 0 || (unsigned long long)start + 2ull * (unsigned int)colors > palette_bytes)
        return -1;
    unsigned int pal[256];
    for (int i = 0; i < colors; i++)
        pal[i] = ui_rgb555(rd16(palette + start + 2 * i));
    if (kit_bitmap_new(out, t->width, rows) != 0)
        return -1;
    const unsigned char *tx = texels + (t->offset & ~7u);
    for (long i = 0, n = (long)t->width * rows; i < n; i++) {
        unsigned int v = tx[i], c, a5;
        switch (format) {
        case 1:   /* A3I5: alpha a3 widened to 5 bits (GBATEK; ffta2map.py:561-564) */
            c = v & 31, a5 = (v >> 5) * 4 + (v >> 5) / 2;
            break;
        case 6:   /* A5I3 (ffta2map.py:558-560) */
            c = v & 7, a5 = v >> 3;
            break;
        default:  /* 256 colours, colour 0 transparent (MapTextureGeometry.c:43-44, :53) */
            c = v, a5 = v ? 31 : 0;
            break;
        }
        out->px[i] = premultiply(pal[c], a5 * 255 / 31);
    }
    return 0;
}

/* --------------------------------------------------------- from the ROM */

static struct {
    unsigned int opened;
    unsigned char *ctrl;
    unsigned int ctrl_size;
    int count;                 /* records, or -1 */
    unsigned char **data;      /* MapData entries by record, loaded on use */
    unsigned int *data_size;
    unsigned char *tried;
} m;

static void reset(void)
{
    if (m.data)
        for (int i = 0; i < m.count; i++)
            free(m.data[i]);
    free(m.ctrl), free(m.data), free(m.data_size), free(m.tried);
    memset(&m, 0, sizeof m);
}

/* MapCtrl.bin of the open ROM, read again after another kit_open (the
 * kit hands out no pointers into it). */
static int load(void)
{
    if (m.ctrl && m.opened == kit_open_count())
        return m.count;
    reset();
    m.opened = kit_open_count();
    m.count = -1;
    if (!kit_ready())
        return -1;
    m.ctrl = romfs_read(ctrl_path, &m.ctrl_size);
    if (!m.ctrl)
        return -1;
    m.count = kit_map_ctrl_count(m.ctrl, m.ctrl_size);
    if (m.count > 0) {
        m.data = calloc((size_t)m.count, sizeof *m.data);
        m.data_size = calloc((size_t)m.count, sizeof *m.data_size);
        m.tried = calloc((size_t)m.count, 1);
        if (!m.data || !m.data_size || !m.tried) {
            reset();
            m.opened = kit_open_count();
            m.count = -1;
        }
    }
    return m.count;
}

/* MapData entry REC (MapResourceLoad.c:127-130), or NULL. */
static const unsigned char *map_data(int rec, unsigned int *size)
{
    *size = 0;
    if (load() < 0 || rec < 0 || rec >= m.count)
        return NULL;
    if (!m.tried[rec]) {
        m.tried[rec] = 1;
        m.data[rec] = romfs_pak_entry(map_idx, map_pak, rec, &m.data_size[rec]);
    }
    *size = m.data_size[rec];
    return m.data[rec];
}

int kit_map_count(void)
{
    return load();
}

int kit_map_record(int rec, KitMapRecord *out)
{
    if (out)
        memset(out, 0, sizeof *out);
    if (load() < 0 || kit_map_ctrl_record(m.ctrl, m.ctrl_size, rec, out) != 0)
        return -1;
    unsigned int size;
    const unsigned char *d = map_data(rec, &size);
    out->textures = kit_map_data_textures(d, size);
    out->palettes = kit_map_data_palettes(d, size);
    if (out->textures < 0 || out->palettes < 0) {
        memset(out, 0, sizeof *out);
        return -1;
    }
    return 0;
}

int kit_map_find(int map_id)
{
    if (map_id < 0 || map_id > 0xffff || load() < 0)
        return -1;
    for (int i = 0; i < m.count; i++)
        if ((int)rd16(m.ctrl + CTRL_FIRST + CTRL_RECORD * i) == map_id)
            return i;
    return -1;
}

int kit_map_texture_info(int rec, int tex, KitMapTexture *out)
{
    KitMapRecord r;
    if (out)
        memset(out, 0, sizeof *out);
    if (!out || load() < 0 || kit_map_ctrl_record(m.ctrl, m.ctrl_size, rec, &r) != 0)
        return -1;
    unsigned int size;
    const unsigned char *d = map_data(rec, &size);
    return kit_map_data_texture(d, size, tex, r.texture_bytes, out);
}

int kit_map_palette_info(int rec, int pal, KitMapPalette *out)
{
    if (out)
        memset(out, 0, sizeof *out);
    if (!out || load() < 0 || rec < 0 || rec >= m.count)
        return -1;
    unsigned int size;
    const unsigned char *d = map_data(rec, &size);
    return kit_map_data_palette(d, size, pal, out);
}

int kit_map_texture_with(int rec, int tex, int pal, int variant, KitBitmap *out)
{
    if (out)
        *out = (KitBitmap){{0, 0, NULL}, NULL};
    KitMapRecord r;
    KitMapTexture t;
    KitMapPalette p;
    if (!out || load() < 0 || kit_map_ctrl_record(m.ctrl, m.ctrl_size, rec, &r) != 0 || variant < 0 ||
        variant >= r.variants || kit_map_texture_info(rec, tex, &t) != 0 || kit_map_palette_info(rec, pal, &p) != 0)
        return -1;
    /* the uploads take texture_bytes and palette_bytes from the entries
     * (MapResourceLoad.c:178-211); an entry shorter than that is not
     * read past */
    unsigned int tsize = 0, psize = 0;
    unsigned char *texels = romfs_pak_entry(tex_idx, tex_pak, r.texdata_entry, &tsize);
    int entry = r.plttdata_entry + (variant < r.palette_entries ? variant : 0);
    unsigned char *colors = romfs_pak_entry(pal_idx, pal_pak, entry, &psize);
    int rc = -1;
    if (texels && colors && tsize >= r.texture_bytes && psize >= (unsigned int)r.palette_bytes)
        rc = kit_map_decode(&t, &p, texels, r.texture_bytes, colors, (unsigned int)r.palette_bytes, out);
    free(texels);
    free(colors);
    return rc;
}

int kit_map_texture(int rec, int tex, int variant, KitBitmap *out)
{
    KitMapTexture t;
    if (out)
        *out = (KitBitmap){{0, 0, NULL}, NULL};
    if (kit_map_texture_info(rec, tex, &t) != 0 || t.palette < 0)
        return -1;
    return kit_map_texture_with(rec, tex, t.palette, variant, out);
}
