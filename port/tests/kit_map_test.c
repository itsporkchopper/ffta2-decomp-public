/* Battle map textures (kit_map.h) against tools/ffta2map.py.
 * kit_map_test ROM OUTDIR ORACLE: ORACLE is the table kit_map_test.sh has
 * ffta2map.py write (R record, P palette descriptor, T texture descriptor,
 * I decoded image: width, rows and the CRC-32 of its premultiplied RGBA).
 * Every record, descriptor and (texture, variant) image is compared; then
 * bad indices, truncated copies, and a sheet of textures as a PNG. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>

#include "kit.h"
#include "kit_map.h"
#include "romfs.h"

static int checks, failures;

#define CHECK(cond, ...) \
    do { \
        checks++; \
        if (!(cond)) { \
            failures++; \
            if (failures <= 30) { \
                printf("FAIL %s:%d: ", __FILE__, __LINE__); \
                printf(__VA_ARGS__); \
                printf("\n"); \
            } \
        } \
    } while (0)

static unsigned int crc_of(const KitBitmap *b)
{
    /* px is 0xAABBGGRR words: bytes R, G, B, A in memory on the
     * little-endian host, the order the oracle hashes */
    return (unsigned int)crc32(0, (const unsigned char *)b->px, (unsigned int)((size_t)b->img.w * b->img.h * 4));
}

static int all_zero(const void *p, size_t n)
{
    const unsigned char *b = p;
    for (size_t i = 0; i < n; i++)
        if (b[i])
            return 0;
    return 1;
}

/* An exact-size heap copy, so a read past N is an ASan error. */
static unsigned char *copy(const unsigned char *d, unsigned int n)
{
    unsigned char *c = malloc(n ? n : 1);
    if (c && n)
        memcpy(c, d, n);
    return c;
}

/* SRC over a checkerboard at X, Y of SHEET (premultiplied source-over). */
static void put(KitBitmap *sheet, const KitBitmap *src, int x0, int y0)
{
    for (int y = 0; y < src->img.h && y0 + y < sheet->img.h; y++)
        for (int x = 0; x < src->img.w && x0 + x < sheet->img.w; x++) {
            unsigned int s = src->px[(size_t)y * src->img.w + x], a = s >> 24;
            unsigned int *d = &sheet->px[(size_t)(y0 + y) * sheet->img.w + x0 + x];
            unsigned int out = 0;
            for (int k = 0; k < 32; k += 8) {
                unsigned int c = (s >> k & 255) + (*d >> k & 255) * (255 - a) / 255;
                out |= (c > 255 ? 255 : c) << k;
            }
            *d = out;
        }
}

enum { MAX_REC = 256, MAX_TEX = 256 };

int main(int argc, char **argv)
{
    if (argc < 4) {
        printf("usage: kit_map_test ROM OUTDIR ORACLE\n");
        return 2;
    }
    KitMapRecord rec;
    KitMapTexture t;
    KitMapPalette p;
    KitBitmap b;

    /* before a ROM is open every call fails */
    CHECK(kit_map_count() == -1, "no ROM: count");
    CHECK(kit_map_record(0, &rec) == -1 && all_zero(&rec, sizeof rec), "no ROM: record");
    CHECK(kit_map_texture(0, 0, 0, &b) == -1 && b.px == NULL, "no ROM: texture");
    CHECK(kit_map_find(6003) == -1, "no ROM: find");

    if (kit_open(argv[1]) != 0) {
        printf("kit_map_test: cannot open %s\n", argv[1]);
        return 1;
    }
    FILE *f = fopen(argv[3], "r");
    if (!f) {
        printf("kit_map_test: no oracle %s\n", argv[3]);
        return 1;
    }

    int count = kit_map_count();
    int orecords = 0, otextures = 0, opalettes = 0, oimages = 0, bound_textures = 0;
    static int first_of_id[0x10000];
    memset(first_of_id, 0xff, sizeof first_of_id);
    static int otex[MAX_REC], opal[MAX_REC], ovar[MAX_REC];
    static int rows_of[MAX_REC][MAX_TEX];
    int format_count[8] = {0};
    int sample[8][2];   /* a (record, texture) of each format, for the sheet */
    memset(sample, 0xff, sizeof sample);
    char line[256];
    while (fgets(line, sizeof line, f)) {
        int i, a[10];
        unsigned int crc;
        if (line[0] == 'R' && sscanf(line, "R %d %d %d %d %d %d %d %d %d %d %d", &i, &a[0], &a[1], &a[2], &a[3], &a[4], &a[5],
                                     &a[6], &a[7], &a[8], &a[9]) == 11) {
            orecords++;
            CHECK(kit_map_record(i, &rec) == 0, "record %d", i);
            CHECK(rec.map_id == a[0] && rec.texture_entries == a[1] && rec.palette_entries == a[2] &&
                      rec.texture_bytes == (unsigned int)a[3] && rec.palette_bytes == a[4],
                  "record %d MapCtrl fields", i);
            CHECK(rec.texdata_entry == a[5] && rec.plttdata_entry == a[6], "record %d entries %d %d (tool %d %d)", i,
                  rec.texdata_entry, rec.plttdata_entry, a[5], a[6]);
            CHECK(rec.textures == a[7] && rec.palettes == a[8] && rec.variants == a[9],
                  "record %d descriptors %d %d variants %d (tool %d %d %d)", i, rec.textures, rec.palettes,
                  rec.variants, a[7], a[8], a[9]);
            if (i >= 0 && i < MAX_REC)
                otex[i] = a[7], opal[i] = a[8], ovar[i] = a[9];
            if (a[0] >= 0 && a[0] < 0x10000 && first_of_id[a[0]] < 0)
                first_of_id[a[0]] = i;
            CHECK(kit_map_find(a[0]) == first_of_id[a[0]], "find map id %d", a[0]);
        } else if (line[0] == 'P' && sscanf(line, "P %d %d %d %d", &i, &a[0], &a[1], &a[2]) == 4) {
            opalettes++;
            CHECK(kit_map_palette_info(i, a[0], &p) == 0 && p.format == a[1] && p.offset == a[2],
                  "record %d palette %d", i, a[0]);
            CHECK(p.start == (a[1] == 2 ? a[2] & ~7 : a[2] & ~15), "record %d palette %d start", i, a[0]);
        } else if (line[0] == 'T' && sscanf(line, "T %d %d %d %d %d %d %d %d %d %d", &i, &a[0], &a[1], &a[2], &a[3], &a[4],
                                            &a[5], &a[6], &a[7], &a[8]) == 10) {
            otextures++;
            /* the pairing kit_map.h documents: the quads naming the
             * descriptor name one PLTT descriptor, and the pair the game
             * binds for it (if any group head names it) is that one */
            CHECK(a[6] == 1, "record %d texture %d: its quads name %d palettes", i, a[0], a[6]);
            CHECK(a[7] == 0 || (a[7] == 1 && a[8] == a[5]), "record %d texture %d: bound to %d palettes (first %d), named %d",
                  i, a[0], a[7], a[8], a[5]);
            bound_textures += a[7] == 1;
            CHECK(kit_map_texture_info(i, a[0], &t) == 0, "record %d texture %d", i, a[0]);
            CHECK(t.width == a[1] && t.height == a[2] && t.format == a[3] && t.offset == (unsigned int)a[4],
                  "record %d texture %d: %dx%d format %d (tool %dx%d format %d)", i, a[0], t.width, t.height, t.format,
                  a[1], a[2], a[3]);
            CHECK(t.palette == a[5], "record %d texture %d palette %d (tool %d)", i, a[0], t.palette, a[5]);
            CHECK(t.transparent0 == (t.format == 4), "record %d texture %d colour 0 rule", i, a[0]);
            if (t.format >= 0 && t.format < 8) {
                format_count[t.format]++;
                if (sample[t.format][0] < 0)
                    sample[t.format][0] = i, sample[t.format][1] = a[0];
            }
            if (i >= 0 && i < MAX_REC && a[0] >= 0 && a[0] < MAX_TEX)
                rows_of[i][a[0]] = t.rows;
        } else if (line[0] == 'I' && sscanf(line, "I %d %d %d %d %d %u", &i, &a[0], &a[1], &a[2], &a[3], &crc) == 6) {
            oimages++;
            int ok = kit_map_texture(i, a[0], a[1], &b);
            CHECK(ok == 0, "record %d texture %d variant %d decodes", i, a[0], a[1]);
            if (ok == 0) {
                CHECK(b.img.w == a[2] && b.img.h == a[3], "record %d texture %d variant %d: %dx%d (tool %dx%d)", i, a[0],
                      a[1], b.img.w, b.img.h, a[2], a[3]);
                CHECK(b.img.w == a[2] && b.img.h == a[3] && crc_of(&b) == crc,
                      "record %d texture %d variant %d: pixels differ from ffta2map", i, a[0], a[1]);
                if (i >= 0 && i < MAX_REC && a[0] >= 0 && a[0] < MAX_TEX)
                    CHECK(rows_of[i][a[0]] == b.img.h, "record %d texture %d rows", i, a[0]);
            }
            kit_bitmap_free(&b);
        }
    }
    fclose(f);

    /* the oracle enumerated what the kit enumerates, and not nothing */
    CHECK(orecords > 0 && orecords == count, "records: kit %d, tool %d", count, orecords);
    int ktextures = 0, kpalettes = 0, kimages = 0, undecodable = 0;
    for (int i = 0; i < count; i++) {
        if (kit_map_record(i, &rec) != 0)
            continue;
        ktextures += rec.textures, kpalettes += rec.palettes;
        for (int k = 0; k < rec.textures; k++)
            for (int v = 0; v < rec.variants; v++) {
                if (kit_map_texture(i, k, v, &b) == 0)
                    kimages++;
                else
                    undecodable++;
                kit_bitmap_free(&b);
            }
    }
    CHECK(otextures > 0 && ktextures == otextures, "textures: kit %d, tool %d", ktextures, otextures);
    CHECK(opalettes > 0 && kpalettes == opalettes, "palettes: kit %d, tool %d", kpalettes, opalettes);
    CHECK(oimages > 0 && kimages == oimages && undecodable == 0, "images: kit %d (%d fail), tool %d", kimages,
          undecodable, oimages);
    printf("formats: 1 (A3I5) %d, 4 (256 colours) %d, 6 (A5I3) %d, other %d\n", format_count[1], format_count[4],
           format_count[6], format_count[0] + format_count[2] + format_count[3] + format_count[5] + format_count[7]);
    printf("textures bound by a group head: %d of %d\n", bound_textures, otextures);

    /* the clan menu's map: id 6003 */
    int clan = kit_map_find(6003);
    CHECK(clan >= 0, "map id 6003 found");
    if (clan >= 0 && kit_map_texture(clan, 0, 0, &b) == 0) {
        printf("map id 6003: record %d, texture 0 %dx%d\n", clan, b.img.w, b.img.h);
        char path[1024];
        snprintf(path, sizeof path, "%s/map_6003.png", argv[2]);
        CHECK(kit_write_png(&b.img, path) == 0, "write %s", path);
        kit_bitmap_free(&b);
    } else {
        CHECK(0, "map id 6003 decodes");
    }

    /* bad indices: every output zeroed */
    CHECK(kit_map_record(-1, &rec) == -1 && all_zero(&rec, sizeof rec), "record -1");
    CHECK(kit_map_record(count, &rec) == -1 && all_zero(&rec, sizeof rec), "record past the count");
    CHECK(kit_map_record(0, NULL) == -1, "record NULL");
    CHECK(kit_map_find(-1) == -1 && kit_map_find(0x10000) == -1 && kit_map_find(0) == -1, "find of absent ids");
    CHECK(kit_map_texture_info(0, -1, &t) == -1 && all_zero(&t, sizeof t), "texture -1");
    CHECK(kit_map_texture_info(0, otex[0], &t) == -1 && all_zero(&t, sizeof t), "texture past the count");
    CHECK(kit_map_texture_info(-1, 0, &t) == -1 && kit_map_texture_info(count, 0, &t) == -1, "texture of a bad record");
    CHECK(kit_map_texture_info(0, 0, NULL) == -1, "texture NULL");
    CHECK(kit_map_palette_info(0, -1, &p) == -1 && all_zero(&p, sizeof p), "palette -1");
    CHECK(kit_map_palette_info(0, opal[0], &p) == -1 && all_zero(&p, sizeof p), "palette past the count");
    CHECK(kit_map_palette_info(count, 0, &p) == -1, "palette of a bad record");
    CHECK(kit_map_texture(0, 0, -1, &b) == -1 && b.px == NULL && b.img.w == 0, "variant -1");
    CHECK(kit_map_texture(0, 0, ovar[0], &b) == -1 && b.px == NULL, "variant past the count");
    CHECK(kit_map_texture(0, otex[0], 0, &b) == -1 && b.px == NULL, "texture past the count decodes nothing");
    CHECK(kit_map_texture(count, 0, 0, &b) == -1 && kit_map_texture(-1, 0, 0, &b) == -1, "decode of a bad record");
    CHECK(kit_map_texture(0, 0, 0, NULL) == -1, "decode into NULL");
    CHECK(kit_map_texture_with(0, 0, -1, 0, &b) == -1 && kit_map_texture_with(0, 0, opal[0], 0, &b) == -1,
          "decode with a bad palette");
    if (kit_map_texture_info(0, 0, &t) == 0 && t.palette >= 0) {
        KitBitmap c;
        CHECK(kit_map_texture(0, 0, 0, &b) == 0 && kit_map_texture_with(0, 0, t.palette, 0, &c) == 0 &&
                  crc_of(&b) == crc_of(&c),
              "the texture's own palette is kit_map_texture's");
        kit_bitmap_free(&b), kit_bitmap_free(&c);
    }

    /* truncated MapCtrl.bin: the count is the whole one or -1 */
    unsigned int csize = 0;
    unsigned char *ctrl = romfs_read("map/rom/MapCtrl.bin", &csize);
    CHECK(ctrl && kit_map_ctrl_count(ctrl, csize) == count, "MapCtrl.bin read");
    CHECK(kit_map_ctrl_count(NULL, 100) == -1, "MapCtrl NULL");
    for (unsigned int n = 0; ctrl && n <= csize; n++) {
        unsigned char *c = copy(ctrl, n);
        int k = kit_map_ctrl_count(c, n);
        CHECK(k == (n >= 0x14u + 0x14u * (unsigned int)count ? count : -1), "MapCtrl cut at %u: %d", n, k);
        CHECK(kit_map_ctrl_record(c, n, count - 1, &rec) == (k < 0 ? -1 : 0), "MapCtrl cut at %u: last record", n);
        free(c);
    }
    free(ctrl);

    /* truncated MapData entries: their sections end at the file's end
     * (ffta2map.py check), so every shorter copy fails */
    int cut_maps[3] = {clan, sample[1][0], sample[6][0]};
    for (int s = 0; s < 3; s++) {
        int r = cut_maps[s];
        if (r < 0)
            continue;
        unsigned int msize = 0;
        unsigned char *md = romfs_pak_entry("map/rom/MapData.idx", "map/rom/MapData.dat", r, &msize);
        CHECK(md && kit_map_data_textures(md, msize) == otex[r] && kit_map_data_palettes(md, msize) == opal[r],
              "MapData %d read", r);
        int bad = 0;
        unsigned int step = msize > 4000 ? 7 : 1;
        for (unsigned int n = 0; md && n < msize; n += step) {
            unsigned char *c = copy(md, n);
            KitMapTexture tt;
            KitMapPalette pp;
            if (kit_map_data_textures(c, n) != -1 || kit_map_data_palettes(c, n) != -1 ||
                kit_map_data_texture(c, n, 0, 0x100000, &tt) != -1 || kit_map_data_palette(c, n, 0, &pp) != -1 ||
                !all_zero(&tt, sizeof tt) || !all_zero(&pp, sizeof pp))
                bad++;
            free(c);
        }
        CHECK(bad == 0, "MapData %d: %d truncated copies read", r, bad);
        /* a section size that runs past the file, a zero size */
        if (md && msize > 0x20) {
            unsigned char *c = copy(md, msize);
            unsigned int first = c[0x10];
            c[first + 4] = 0xff, c[first + 5] = 0xff, c[first + 6] = 0xff, c[first + 7] = 0x7f;
            CHECK(kit_map_data_textures(c, msize) == -1, "MapData %d: section past the end", r);
            memset(c + first + 4, 0, 4);
            CHECK(kit_map_data_textures(c, msize) == -1, "MapData %d: section of size 0", r);
            free(c);
        }
        free(md);
    }

    /* truncated texels and palettes */
    if (kit_map_record(clan, &rec) == 0 && kit_map_texture_info(clan, 0, &t) == 0 &&
        kit_map_palette_info(clan, t.palette, &p) == 0) {
        unsigned int tsize = 0, psize = 0;
        unsigned char *tx = romfs_pak_entry("map/rom/TexData.idx", "map/rom/TexData.dat", rec.texdata_entry, &tsize);
        unsigned char *pl = romfs_pak_entry("map/rom/PlttData.idx", "map/rom/PlttData.dat", rec.plttdata_entry, &psize);
        KitBitmap full;
        CHECK(tx && pl && kit_map_decode(&t, &p, tx, rec.texture_bytes, pl, (unsigned int)rec.palette_bytes, &full) == 0,
              "6003 decodes from its entries");
        for (unsigned int n = 0; tx && full.px && n <= rec.texture_bytes; n += n < 1024 ? 1 : 997) {
            unsigned char *c = copy(tx, n);
            int want = (int)(n / (unsigned int)t.width);
            int rc = kit_map_decode(&t, &p, c, n, pl, (unsigned int)rec.palette_bytes, &b);
            if (want == 0) {
                CHECK(rc == -1 && b.px == NULL, "texels cut at %u: no rows", n);
            } else {
                CHECK(rc == 0 && b.img.h == want && b.img.w == t.width &&
                          memcmp(b.px, full.px, (size_t)want * t.width * 4) == 0,
                      "texels cut at %u: %d rows, the same pixels", n, want);
            }
            kit_bitmap_free(&b);
            free(c);
        }
        int need = p.start + 2 * t.colors;
        for (int n = 0; pl && full.px && n <= need; n++) {
            unsigned char *c = copy(pl, (unsigned int)n);
            int rc = kit_map_decode(&t, &p, tx, rec.texture_bytes, c, (unsigned int)n, &b);
            CHECK(n < need ? rc == -1 && b.px == NULL : rc == 0 && crc_of(&b) == crc_of(&full), "palette cut at %d", n);
            kit_bitmap_free(&b);
            free(c);
        }
        KitMapTexture odd = t;
        odd.format = 3;
        CHECK(kit_map_decode(&odd, &p, tx, rec.texture_bytes, pl, (unsigned int)rec.palette_bytes, &b) == -1,
              "format 3 is not decoded");
        odd.format = 4, odd.width = 0;
        CHECK(kit_map_decode(&odd, &p, tx, rec.texture_bytes, pl, (unsigned int)rec.palette_bytes, &b) == -1,
              "width 0");
        CHECK(kit_map_decode(NULL, &p, tx, 1, pl, 1, &b) == -1 && kit_map_decode(&t, &p, NULL, 1, pl, 1, &b) == -1,
              "NULL inputs");
        kit_bitmap_free(&full);
        free(tx);
        free(pl);
    }

    /* the sheet: 6003, the first A3I5 and A5I3 textures, and record 0's
     * first, side by side over a checkerboard */
    int picks[4][2] = {{clan, 0}, {sample[1][0], sample[1][1]}, {sample[6][0], sample[6][1]}, {0, 0}};
    KitBitmap sheet;
    if (kit_bitmap_new(&sheet, 4 * 264, 1024) == 0) {
        for (int y = 0; y < sheet.img.h; y++)
            for (int x = 0; x < sheet.img.w; x++)
                sheet.px[(size_t)y * sheet.img.w + x] = ((x >> 3) ^ (y >> 3)) & 1 ? UI_RGBA(90, 90, 100, 255)
                                                                                   : UI_RGBA(60, 60, 70, 255);
        for (int k = 0; k < 4; k++) {
            if (picks[k][0] >= 0 && kit_map_texture(picks[k][0], picks[k][1], 0, &b) == 0) {
                put(&sheet, &b, k * 264, 0);
                printf("sheet %d: record %d texture %d (%dx%d)\n", k, picks[k][0], picks[k][1], b.img.w, b.img.h);
            }
            kit_bitmap_free(&b);
        }
        char path[1024];
        snprintf(path, sizeof path, "%s/map_textures.png", argv[2]);
        CHECK(kit_write_png(&sheet.img, path) == 0, "write %s", path);
        kit_bitmap_free(&sheet);
    }

    /* another open reads the ROM again */
    if (kit_open(argv[1]) == 0)
        CHECK(kit_map_count() == count && kit_map_find(6003) == clan, "after a second open");

    printf("kit_map_test: %d checks, %d failures\n", checks, failures);
    return failures != 0;
}
