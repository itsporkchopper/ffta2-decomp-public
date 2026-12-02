/* Effect resource pictures (kit_efx.h) against tools/ffta2efx.py and the
 * decodes kit_efx_test.sh adds. kit_efx_test ROM OUTDIR ORACLE: ORACLE is
 * the table the script writes (F file, N candidate name, P payload, T
 * texture, S sprite, R sprite record, L logical frame, C colour transfer, O
 * OAM sprite, Q OAM part, OI OAM frame image, B BG3). The test writes the
 * same table from the kit, over an exact-size heap copy of every file (so a
 * read past the file is an ASan error), and compares it line by line; then
 * paths, names against romfs_read, bad arguments, truncated and corrupted
 * copies, a second kit_open, and contact sheets as PNGs. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>

#include "kit.h"
#include "kit_efx.h"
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
    return (unsigned int)crc32(0, (const unsigned char *)b->px, (unsigned int)((size_t)b->img.w * b->img.h * 4));
}

static unsigned char *copy(const unsigned char *d, unsigned int n)
{
    unsigned char *c = malloc(n ? n : 1);
    if (c && n)
        memcpy(c, d, n);
    return c;
}

static int all_zero(const void *p, size_t n)
{
    const unsigned char *b = p;
    for (size_t i = 0; i < n; i++)
        if (b[i])
            return 0;
    return 1;
}

/* ------------------------------------------------------ the table */

static char **mine;
static int mine_n, mine_cap;

static void emit(const char *fmt, ...)
{
    char buf[1024];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    if (mine_n == mine_cap) {
        mine_cap = mine_cap ? 2 * mine_cap : 4096;
        mine = realloc(mine, (size_t)mine_cap * sizeof *mine);
        if (!mine)
            exit(3);
    }
    mine[mine_n] = malloc(strlen(buf) + 1);
    if (!mine[mine_n])
        exit(3);
    strcpy(mine[mine_n++], buf);
}

static const int KINDS[7] = {KIT_EFX_TEXTURE, KIT_EFX_SPRITE, KIT_EFX_SEQUENCE, KIT_EFX_MESH,
                             KIT_EFX_COLOR, KIT_EFX_OAM, KIT_EFX_BG3};

static void table_file(int fi)
{
    KitEfxInfo info;
    unsigned int size;
    const unsigned char *rom = kit_efx_bytes(fi, &size);
    CHECK(kit_efx_info(fi, &info) == 0 && rom, "info %d", fi);
    unsigned char *d = copy(rom, size);
    char id[24];
    if (info.sub < 0)
        snprintf(id, sizeof id, "%d", info.slot);
    else
        snprintf(id, sizeof id, "%d.%d", info.slot, info.sub);
    int counts[7] = {info.textures, info.sprites, info.sequences, info.meshes, info.colors, info.oams, info.bg3s};
    emit("F %d %s %d %d %u %d %d %d %d %d %d %d %d %d %d", fi, id, info.slot, info.sub, info.size, info.version,
         info.chunks, counts[0], counts[1], counts[2], counts[3], counts[4], counts[5], counts[6], info.names);
    for (int k = 0; k < info.names; k++)
        emit("N %d %d %s", fi, k, kit_efx_name(fi, k));
    for (int kk = 0; kk < 7; kk++) {
        int kind = KINDS[kk];
        for (int i = 0; i < counts[kk]; i++) {
            KitEfxPayload pl;
            CHECK(kit_efx_data_payload(d, size, kind, i, &pl) == 0, "payload %d %x %d", fi, kind, i);
            emit("P %d %d %d %d %d %u %u %u", fi, kind, i, pl.id, pl.number, pl.chunk, pl.payload, pl.end);
            KitBitmap b;
            if (kind == KIT_EFX_TEXTURE) {
                KitEfxTexture t;
                CHECK(kit_efx_data_texture(d, size, i, &t) == 0, "texture %d %d", fi, i);
                if (t.format == 0xff) {
                    emit("T %d %d %d 255", fi, i, t.number);
                    continue;
                }
                char tail[64] = "-";
                if (kit_efx_data_texture_image(d, size, i, &b) == 0) {
                    snprintf(tail, sizeof tail, "%d %d %u", b.img.w, b.img.h, crc_of(&b));
                    kit_bitmap_free(&b);
                }
                emit("T %d %d %d %d %d %d %d %d %u %u %u %u %s", fi, i, t.number, t.format, t.gx, t.width, t.height,
                     t.palette_code, t.palette_offset, t.palette_bytes, t.texel_offset, t.texel_bytes, tail);
            } else if (kind == KIT_EFX_SPRITE) {
                KitEfxSprite s;
                CHECK(kit_efx_data_sprite(d, size, i, &s) == 0, "sprite %d %d", fi, i);
                char ids[512] = "";
                for (int k = 0; k < s.textures; k++) {
                    size_t l = strlen(ids);
                    snprintf(ids + l, sizeof ids - l, "%s%d", k ? " " : "", kit_efx_data_sprite_texture_number(d, size, i, k));
                }
                emit("S %d %d %d %d %d %d %d %s", fi, i, s.number, s.records, s.textures, s.logical_frames, s.byte3, ids);
                for (int r = 0; r < s.records; r++) {
                    KitEfxSpriteRecord rc;
                    CHECK(kit_efx_data_sprite_record(d, size, i, r, &rc) == 0, "record %d %d %d", fi, i, r);
                    char img[32] = "-";
                    if (kit_efx_data_sprite_image(d, size, i, r, &b) == 0) {
                        CHECK(b.img.w == rc.src.w && b.img.h == rc.src.h, "crop size %d %d %d", fi, i, r);
                        snprintf(img, sizeof img, "%u", crc_of(&b));
                        kit_bitmap_free(&b);
                    }
                    emit("R %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %u %d %d %d %d %d %s",
                         fi, i, r, rc.flags, rc.texture_index, rc.x[0], rc.y[0], rc.z[0], rc.x[1], rc.y[1], rc.z[1],
                         rc.x[2], rc.y[2], rc.z[2], rc.x[3], rc.y[3], rc.z[3], rc.u[0], rc.v[0], rc.u[1], rc.v[1],
                         rc.u[2], rc.v[2], rc.u[3], rc.v[3], rc.rgba, rc.texture, rc.src.x, rc.src.y, rc.src.w,
                         rc.src.h, img);
                }
                for (int f = 0;; f++) {
                    int first, count;
                    if (kit_efx_data_sprite_frame(d, size, i, f, &first, &count) < 0) {
                        CHECK(f == s.logical_frames || f > 0, "frames end %d %d at %d", fi, i, f);
                        break;
                    }
                    emit("L %d %d %d %d %d", fi, i, f, first, count);
                }
            } else if (kind == KIT_EFX_COLOR) {
                KitEfxColor c;
                CHECK(kit_efx_data_color(d, size, i, &c) == 0, "colour %d %d", fi, i);
                emit("C %d %d %d %d %d %u %u", fi, i, c.number, c.word0, c.byte2, c.data_offset, c.data_bytes);
            } else if (kind == KIT_EFX_OAM) {
                KitEfxOam o;
                CHECK(kit_efx_data_oam(d, size, i, &o) == 0, "oam %d %d", fi, i);
                emit("O %d %d %d %d %d %u %u %d", fi, i, o.number, o.frames, o.parts, o.graphics_offset,
                     o.graphics_bytes, kit_efx_data_oam_color(d, size, i));
                for (int f = 0; f < o.frames; f++) {
                    int n = kit_efx_data_oam_frame_parts(d, size, i, f);
                    for (int p = 0; p < n; p++) {
                        KitEfxOamPart q;
                        CHECK(kit_efx_data_oam_part(d, size, i, f, p, &q) == 0, "part");
                        emit("Q %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d", fi, i, f, p, q.x, q.y,
                             q.affine, q.unk05, q.hflip, q.vflip, q.double_size, q.unk09, q.color_mode, q.shape,
                             q.size, q.palette, q.tile, q.w, q.h);
                    }
                    int ox, oy;
                    if (kit_efx_data_oam_image(d, size, i, f, -1, &b, &ox, &oy) == 0) {
                        emit("OI %d %d %d %d %d %d %d %u", fi, i, f, b.img.w, b.img.h, ox, oy, crc_of(&b));
                        kit_bitmap_free(&b);
                    } else {
                        emit("OI %d %d %d -", fi, i, f);
                    }
                }
            } else if (kind == KIT_EFX_BG3) {
                KitEfxBg3 g;
                CHECK(kit_efx_data_bg3(d, size, i, &g) == 0, "bg3 %d %d", fi, i);
                char img[32] = "-";
                if (kit_efx_data_bg3_image(d, size, i, &b) == 0) {
                    snprintf(img, sizeof img, "%u", crc_of(&b));
                    kit_bitmap_free(&b);
                }
                emit("B %d %d %d %u %u %d %u %u %u %u %s", fi, i, g.number, g.width, g.height, g.format,
                     g.palette_offset, g.palette_bytes, g.data_offset, g.data_bytes, img);
            }
        }
    }
    free(d);
}

static void compare(const char *path)
{
    FILE *f = fopen(path, "r");
    CHECK(f != NULL, "open %s", path);
    if (!f)
        return;
    char line[2048];
    int n = 0, shown = 0;
    while (fgets(line, sizeof line, f)) {
        line[strcspn(line, "\n")] = 0;
        int ok = n < mine_n && strcmp(line, mine[n]) == 0;
        CHECK(ok, "line %d", n + 1);
        if (!ok && shown++ < 8)
            printf("  oracle: %s\n  kit:    %s\n", line, n < mine_n ? mine[n] : "(none)");
        n++;
    }
    fclose(f);
    CHECK(n == mine_n, "oracle %d lines, kit %d", n, mine_n);
    printf("compared %d oracle lines\n", n);
}

/* ------------------------------------------------------ the sheets */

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

typedef struct {
    KitBitmap sheet;
    int x, y, row, w;
} Sheet;

static void sheet_new(Sheet *s, int w, int h)
{
    memset(s, 0, sizeof *s);
    s->w = w;
    if (kit_bitmap_new(&s->sheet, w, h) != 0)
        return;
    for (int y = 0; y < h; y++)   /* checkerboard, so alpha shows */
        for (int x = 0; x < w; x++)
            s->sheet.px[(size_t)y * w + x] = ((x / 8 + y / 8) & 1) ? 0xff404040u : 0xff606060u;
}

static void sheet_add(Sheet *s, const KitBitmap *b)
{
    if (s->x + b->img.w > s->w)
        s->x = 0, s->y += s->row + 4, s->row = 0;
    put(&s->sheet, b, s->x, s->y);
    s->x += b->img.w + 4;
    if (b->img.h > s->row)
        s->row = b->img.h;
}

static void sheet_write(Sheet *s, const char *dir, const char *name)
{
    char path[512];
    snprintf(path, sizeof path, "%s/%s", dir, name);
    CHECK(s->sheet.px && kit_write_png(&s->sheet.img, path) == 0, "write %s", path);
    printf("wrote %s\n", path);
    kit_bitmap_free(&s->sheet);
}

/* ------------------------------------------------------------ main */

int main(int argc, char **argv)
{
    if (argc < 4) {
        printf("usage: kit_efx_test ROM OUTDIR ORACLE\n");
        return 2;
    }
    /* before kit_open: no ROM */
    CHECK(kit_efx_count() == -1 && kit_efx_find("effect/common/c_all.efx") == -1 && !kit_efx_bytes(0, NULL),
          "calls before kit_open fail");
    if (kit_open(argv[1]) != 0) {
        printf("kit_open failed\n");
        return 1;
    }
    int count = kit_efx_count();
    CHECK(count == 421, "%d EFX files", count);

    /* the table against the oracle */
    for (int fi = 0; fi < count; fi++)
        table_file(fi);
    compare(argv[3]);

    /* paths: the game's own strings (kit_static_string at the symbols of kit_efx.h) */
    char buf[64], want[128];
    struct { int kind; unsigned int n; int lang; unsigned int prefix, format; } P[] = {
        {KIT_EFX_COMMON, 0, 0, 0x0211c140, 0}, {KIT_EFX_EVENT, 7, 0, 0x0211c158, 0x0211c168},
        {KIT_EFX_MAP_COMMON, 42, 0, 0x0211c174, 0x0211c188}, {KIT_EFX_MAGIC, 123, 0, 0x0211c194, 0x0211c1a4},
        {KIT_EFX_MAGIC_5, 5, 0, 0x0211c194, 0x0211c1a4}, {KIT_EFX_WORLDMAP, 0, 2, 0x0211c1b0, 0},
        {KIT_EFX_AUCTION, 0, 3, 0x0211c1d4, 0}, {KIT_EFX_TITLE, 0, 0, 0x0211c1f8, 0},
        {KIT_EFX_TITLELOOP, 9, 1, 0x0211c218, 0x0211c230},
    };
    static const char *const codes[4] = {"us", "de", "es", "fr"};
    for (size_t k = 0; k < sizeof P / sizeof *P; k++) {
        const char *pre = kit_static_string(P[k].prefix), *fmt = P[k].format ? kit_static_string(P[k].format) : "";
        CHECK(pre && fmt, "static strings %zu", k);
        if (!pre || !fmt)
            continue;
        char suffix[64];
        if (strchr(pre, '%'))
            snprintf(want, sizeof want, pre, codes[P[k].lang]);   /* "%s" formats */
        else
            snprintf(want, sizeof want, "%s", pre);
        if (P[k].format) {
            snprintf(suffix, sizeof suffix, fmt, P[k].n);
            strcat(want, suffix);
        }
        CHECK(kit_efx_path(P[k].kind, P[k].n, P[k].lang, buf, sizeof buf) == (int)strlen(want) && strcmp(buf, want) == 0,
              "path kind %d: %s, game %s", P[k].kind, buf, want);
    }
    CHECK(kit_efx_path(KIT_EFX_WORLDMAP, 0, 4, buf, sizeof buf) == -1 && buf[0] == 0, "bad language");
    CHECK(kit_efx_path(KIT_EFX_TITLELOOP, 0, -1, buf, sizeof buf) == -1, "bad language 2");
    CHECK(kit_efx_path(9, 0, 0, buf, sizeof buf) == -1 && kit_efx_path(-1, 0, 0, buf, sizeof buf) == -1, "bad kind");
    CHECK(kit_efx_path(KIT_EFX_COMMON, 0, 0, buf, 10) == -1 && buf[0] == 0, "short buffer");
    CHECK(kit_efx_path(KIT_EFX_COMMON, 0, 0, NULL, 10) == -1 && kit_efx_path(KIT_EFX_COMMON, 0, 0, buf, 0) == -1,
          "no buffer");

    /* names: romfs_read gives the same bytes; find and at agree */
    int named = 0, unnamed = -1, title = -1, worldmap = -1;
    for (int fi = 0; fi < count; fi++) {
        KitEfxInfo info;
        kit_efx_info(fi, &info);
        CHECK(kit_efx_at(info.slot, info.sub) == fi, "at %d", fi);
        if (info.names > 0)
            named++;
        else
            unnamed = fi;
        unsigned int size, rs;
        const unsigned char *d = kit_efx_bytes(fi, &size);
        for (int k = 0; k < info.names; k++) {
            const char *nm = kit_efx_name(fi, k);
            CHECK(kit_efx_find(nm) == fi, "find %s", nm);
            if (k > 0 && strncmp(nm, "effect/common/", 14) != 0)
                continue;
            unsigned char *r = romfs_read(nm, &rs);
            CHECK(r && rs == size && memcmp(r, d, size) == 0, "romfs_read %s", nm);
            free(r);
            if (strcmp(nm, "effect/common/c_all_title.efx") == 0)
                title = fi;
            if (strcmp(nm, "effect/common/us/c_all_worldmap.efx") == 0)
                worldmap = fi;
        }
        CHECK(kit_efx_name(fi, info.names) == NULL && kit_efx_name(fi, -1) == NULL, "name past %d", fi);
    }
    CHECK(named == 420 && unnamed >= 0, "%d named files", named);
    if (unnamed >= 0) {
        KitEfxInfo info;
        kit_efx_info(unnamed, &info);
        CHECK(info.slot == 590 && info.sub == 0, "unnamed file is %d.%d", info.slot, info.sub);
    }
    CHECK(title >= 0 && worldmap >= 0, "title %d, worldmap %d", title, worldmap);
    CHECK(kit_efx_find("effect/common/c_all_title.efx") == title, "find title");
    CHECK(kit_efx_find("") == -1 && kit_efx_find(NULL) == -1, "find empty");
    CHECK(kit_efx_find("master/pc.idx") == -1 || kit_efx_find("master/pc.idx") >= 0, "find non-EFX path runs");
    CHECK(kit_efx_find("menu/dst_bin/menu_color.bin") == -1, "a non-EFX file");
    CHECK(kit_efx_at(590, 0) == unnamed && kit_efx_at(-1, -1) == -1 && kit_efx_at(99999, 0) == -1, "at");

    /* bad arguments */
    {
        KitEfxInfo info;
        KitEfxTexture t;
        KitEfxSprite s;
        KitEfxSpriteRecord rc;
        KitEfxOam o;
        KitEfxOamPart q;
        KitEfxBg3 g;
        KitEfxColor c;
        KitEfxPayload pl;
        KitBitmap b;
        int first = 7, cnt = 7, ox = 7, oy = 7;
        memset(&info, 0x55, sizeof info);
        CHECK(kit_efx_info(-1, &info) == -1 && all_zero(&info, sizeof info), "info -1 zeroes");
        CHECK(kit_efx_info(count, &info) == -1 && kit_efx_info(0, NULL) == -1, "info past");
        CHECK(kit_efx_name_count(-1) == -1 && kit_efx_name_count(count) == -1, "name count");
        unsigned int sz = 9;
        CHECK(kit_efx_bytes(count, &sz) == NULL && sz == 0, "bytes past");
        memset(&t, 0x55, sizeof t);
        CHECK(kit_efx_texture(title, -1, &t) == -1 && all_zero(&t, sizeof t), "texture -1");
        CHECK(kit_efx_texture(title, 1000, &t) == -1 && kit_efx_texture(-1, 0, &t) == -1, "texture past");
        CHECK(kit_efx_texture(title, 0, NULL) == -1, "texture NULL");
        memset(&b, 0x55, sizeof b);
        CHECK(kit_efx_texture_image(title, -1, &b) == -1 && all_zero(&b, sizeof b), "texture image -1");
        CHECK(kit_efx_texture_image(title, 0, NULL) == -1, "texture image NULL");
        CHECK(kit_efx_sprite(title, 99, &s) == -1 && all_zero(&s, sizeof s), "sprite past");
        memset(&rc, 0x55, sizeof rc);
        CHECK(kit_efx_sprite_record(title, 0, -1, &rc) == -1 && all_zero(&rc, sizeof rc), "record -1");
        CHECK(kit_efx_sprite_record(title, 0, 100000, &rc) == -1, "record past");
        CHECK(kit_efx_sprite_frame(title, 0, -1, &first, &cnt) == -1 && first == 0 && cnt == 0, "frame -1");
        CHECK(kit_efx_sprite_frame(title, 0, 100000, NULL, NULL) == -1, "frame past");
        CHECK(kit_efx_sprite_image(title, 0, -1, &b) == -1 && all_zero(&b, sizeof b), "sprite image -1");
        CHECK(kit_efx_oam(title, 5, &o) == -1 && all_zero(&o, sizeof o), "oam past");
        memset(&q, 0x55, sizeof q);
        CHECK(kit_efx_oam_part(title, 0, 0, -1, &q) == -1 && all_zero(&q, sizeof q), "part -1");
        CHECK(kit_efx_oam_part(title, 0, 99, 0, &q) == -1 && kit_efx_oam_part(title, 0, -1, 0, &q) == -1, "part frame");
        CHECK(kit_efx_oam_image(title, 0, 0, -2, &b, &ox, &oy) == -1 && ox == 0 && oy == 0 && all_zero(&b, sizeof b),
              "oam image colour -2");
        CHECK(kit_efx_oam_image(title, 0, 0, 99, &b, NULL, NULL) == -1, "oam image colour past");
        CHECK(kit_efx_oam_image(title, 0, 99, -1, &b, NULL, NULL) == -1, "oam image frame past");
        CHECK(kit_efx_bg3(title, 0, &g) == -1 && all_zero(&g, sizeof g), "title has no BG3");
        CHECK(kit_efx_color(title, 1, &c) == -1 && all_zero(&c, sizeof c), "colour past");
        CHECK(kit_efx_payload(title, KIT_EFX_TEXTURE, -1, &pl) == -1 && kit_efx_payload(title, 256, 0, &pl) == -1 &&
              kit_efx_payload(title, KIT_EFX_TEXTURE, 0, NULL) == -1, "payload args");
        CHECK(kit_efx_data_info(NULL, 100, &info) == -1 && kit_efx_data_find(NULL, 0, KIT_EFX_TEXTURE, 0) == -1, "NULL data");
        CHECK(kit_efx_data_find(kit_efx_bytes(title, &sz), sz, KIT_EFX_TEXTURE, 256) == -1, "find number 256");
    }

    /* truncated and corrupted copies of the title file */
    {
        unsigned int size;
        const unsigned char *rom = kit_efx_bytes(title, &size);
        KitEfxInfo whole, info;
        kit_efx_data_info(rom, size, &whole);
        /* chunk ends: a copy cut there is a valid shorter file */
        unsigned int ends[512];
        int nends = 0;
        for (unsigned int p = 16; p < size && nends < 512; p += (unsigned int)(rom[p] | rom[p + 1] << 8 | rom[p + 2] << 16))
            ends[nends++] = p;
        int cut_ok = 0, cut_bad = 0;
        for (unsigned int n = 0; n < size; n += (n < 64 ? 1 : 97)) {
            unsigned char *c = copy(rom, n);
            int boundary = 0;
            for (int k = 0; k < nends; k++)
                boundary |= ends[k] == n;
            int rc = kit_efx_data_info(c, n, &info);
            if (boundary && n >= 16) {
                CHECK(rc == 0 && info.chunks < whole.chunks, "cut at chunk end %u", n);
                cut_ok++;
            } else {
                CHECK(rc == -1 && all_zero(&info, sizeof info), "cut at %u parses", n);
                KitBitmap b;
                KitEfxTexture t;
                CHECK(kit_efx_data_texture(c, n, 0, &t) == -1 && kit_efx_data_texture_image(c, n, 0, &b) == -1 &&
                      kit_efx_data_sprite_image(c, n, 0, 0, &b) == -1 && kit_efx_data_oam_image(c, n, 0, 0, -1, &b, NULL, NULL) == -1,
                      "cut at %u decodes", n);
                cut_bad++;
            }
            free(c);
        }
        for (int k = 1; k < nends; k++) {   /* every chunk end too */
            unsigned char *c = copy(rom, ends[k]);
            CHECK(kit_efx_data_info(c, ends[k], &info) == 0 && info.chunks == k, "cut at chunk %d", k);
            free(c);
            c = copy(rom, ends[k] - 1);
            CHECK(kit_efx_data_info(c, ends[k] - 1, &info) == -1, "cut before chunk %d end", k);
            free(c);
        }
        CHECK(cut_ok >= 0 && cut_bad > 50, "cuts %d %d", cut_ok, cut_bad);

        unsigned char *c = copy(rom, size);
        KitEfxPayload pl;
        KitEfxTexture t;
        KitBitmap b;
        /* magic */
        c[6] = '1';
        CHECK(kit_efx_data_info(c, size, &info) == -1, "magic EFX0011");
        c[6] = rom[6];
        memcpy(c, "EFX0009", 7);
        CHECK(kit_efx_data_info(c, size, &info) == 0 && info.version == 9, "EFX0009 accepted");
        memcpy(c, rom, 8);
        /* first chunk length 8, then past the file */
        c[16] = 8, c[17] = c[18] = c[19] = 0;
        CHECK(kit_efx_data_info(c, size, &info) == -1, "chunk length 8");
        c[16] = c[17] = c[18] = 0xff, c[19] = 0x7f;
        CHECK(kit_efx_data_info(c, size, &info) == -1, "chunk length past the file");
        c[16] = 0, c[17] = 0, c[18] = 0, c[19] = 0x80;
        CHECK(kit_efx_data_info(c, size, &info) == -1, "negative chunk length");
        memcpy(c + 16, rom + 16, 4);
        /* texture 0: height that runs past the chunk; a format with a palette and no rule */
        kit_efx_data_payload(c, size, KIT_EFX_TEXTURE, 0, &pl);
        c[pl.payload + 6] = 0xff, c[pl.payload + 7] = 0x7f;
        CHECK(kit_efx_data_texture(c, size, 0, &t) == -1 && kit_efx_data_texture_image(c, size, 0, &b) == -1 &&
              kit_efx_data_info(c, size, &info) == 0, "texture height past the chunk");
        memcpy(c + pl.payload + 6, rom + pl.payload + 6, 2);
        c[pl.payload] = 3;
        CHECK(kit_efx_data_texture(c, size, 0, &t) == -1, "format 3 with a palette code");
        c[pl.payload] = 0xff;
        CHECK(kit_efx_data_texture(c, size, 0, &t) == 0 && t.format == 0xff && kit_efx_data_texture_image(c, size, 0, &b) == -1,
              "format 0xff: no texture");
        c[pl.payload] = 8;
        CHECK(kit_efx_data_texture_image(c, size, 0, &b) == -1, "format 8 not decoded");
        c[pl.payload] = rom[pl.payload];
        c[pl.payload + 2] = 4;   /* 4 colours: too few for its format */
        CHECK(kit_efx_data_texture(c, size, 0, &t) == 0 && kit_efx_data_texture_image(c, size, 0, &b) == -1,
              "palette too small");
        c[pl.payload + 2] = rom[pl.payload + 2];
        /* sprite 0: record count past the chunk; texture number not in the file */
        kit_efx_data_payload(c, size, KIT_EFX_SPRITE, 0, &pl);
        c[pl.payload] = 0xff, c[pl.payload + 1] = 0xff;
        KitEfxSprite s;
        CHECK(kit_efx_data_sprite(c, size, 0, &s) == -1 && kit_efx_data_sprite_image(c, size, 0, 0, &b) == -1,
              "sprite records past the chunk");
        memcpy(c + pl.payload, rom + pl.payload, 2);
        kit_efx_data_sprite(c, size, 0, &s);
        unsigned int ids = pl.payload + 8 + 0x70u * (unsigned int)s.records;
        c[ids] = 250;
        KitEfxSpriteRecord rc;
        CHECK(kit_efx_data_sprite_record(c, size, 0, 0, &rc) == 0 && rc.texture == -1 && rc.src.w == 0 &&
              kit_efx_data_sprite_image(c, size, 0, 0, &b) == -1, "sprite texture not in the file");
        c[ids] = rom[ids];
        /* OAM 0: graphics size past the chunk, tile past the graphics, colour transfer bytes */
        kit_efx_data_payload(c, size, KIT_EFX_OAM, 0, &pl);
        KitEfxOam o;
        kit_efx_data_oam(c, size, 0, &o);
        unsigned int gw = o.graphics_offset - 4;
        c[gw + 3] = 0x7f;
        CHECK(kit_efx_data_oam(c, size, 0, &o) == -1 && kit_efx_data_oam_image(c, size, 0, 0, -1, &b, NULL, NULL) == -1,
              "oam graphics past the chunk");
        c[gw + 3] = rom[gw + 3];
        unsigned int part0 = pl.payload + 2;
        c[part0 + 16] = 0xff, c[part0 + 17] = 0x03;
        CHECK(kit_efx_data_oam_image(c, size, 0, 0, -1, &b, NULL, NULL) == -1, "oam tile past the graphics");
        memcpy(c + part0 + 16, rom + part0 + 16, 2);
        c[part0 + 12] = 3;
        CHECK(kit_efx_data_oam_image(c, size, 0, 0, -1, &b, NULL, NULL) == -1, "oam shape 3");
        c[part0 + 12] = rom[part0 + 12];
        CHECK(kit_efx_data_oam_image(c, size, 0, 0, -1, &b, NULL, NULL) == 0, "oam restored");
        kit_bitmap_free(&b);
        kit_efx_data_payload(c, size, KIT_EFX_COLOR, 0, &pl);
        c[pl.payload + 6] = 0x7f;
        KitEfxColor col;
        CHECK(kit_efx_data_color(c, size, 0, &col) == -1 && kit_efx_data_oam_image(c, size, 0, 0, -1, &b, NULL, NULL) == -1,
              "colour bytes past the chunk");
        c[pl.payload + 6] = rom[pl.payload + 6];
        c[pl.payload + 3] = 2, c[pl.payload + 4] = c[pl.payload + 5] = 0;   /* one colour */
        CHECK(kit_efx_data_oam_image(c, size, 0, 0, -1, &b, NULL, NULL) == -1, "oam colour past the transfer");
        free(c);

        /* a second chunk with texture 0's key, appended: the key finds it */
        KitEfxPayload t0, t1;
        kit_efx_data_payload(rom, size, KIT_EFX_TEXTURE, 0, &t0);
        kit_efx_data_payload(rom, size, KIT_EFX_TEXTURE, 1, &t1);
        unsigned int extra = t1.end - t1.chunk;
        c = malloc(size + extra);
        memcpy(c, rom, size);
        memcpy(c + size, rom + t1.chunk, extra);
        c[size + 12 + 3] = (unsigned char)t0.number;
        CHECK(kit_efx_data_info(c, size + extra, &info) == 0 && info.textures == whole.textures + 1 &&
              kit_efx_data_find(c, size + extra, KIT_EFX_TEXTURE, t0.number) == whole.textures &&
              kit_efx_data_find(rom, size, KIT_EFX_TEXTURE, t0.number) == 0, "a later chunk of a key refills it");
        free(c);
    }
    /* BG3: a file that has one */
    {
        int bf = -1;
        for (int fi = 0; fi < count && bf < 0; fi++) {
            KitEfxInfo info;
            kit_efx_info(fi, &info);
            if (info.bg3s)
                bf = fi;
        }
        unsigned int size;
        const unsigned char *rom = kit_efx_bytes(bf, &size);
        unsigned char *c = copy(rom, size);
        KitEfxPayload pl;
        KitEfxBg3 g;
        KitBitmap b;
        kit_efx_data_payload(c, size, KIT_EFX_BG3, 0, &pl);
        c[pl.payload + 8] = 9;
        CHECK(kit_efx_data_bg3(c, size, 0, &g) == 0 && g.palette_bytes == 0 && kit_efx_data_bg3_image(c, size, 0, &b) == -1,
              "BG3 format 9");
        c[pl.payload + 8] = 8;
        c[pl.payload] = 64;
        CHECK(kit_efx_data_bg3_image(c, size, 0, &b) == -1, "BG3 64 wide");
        c[pl.payload] = rom[pl.payload];
        c[pl.payload + 13] = 0x7f;
        CHECK(kit_efx_data_bg3(c, size, 0, &g) == -1, "BG3 data past the chunk");
        free(c);
        c = copy(rom, pl.payload + 100);
        CHECK(kit_efx_data_bg3(c, pl.payload + 100, 0, &g) == -1, "BG3 truncated");
        free(c);
    }

    /* contact sheets */
    {
        Sheet s;
        KitBitmap b;
        KitEfxInfo info;
        sheet_new(&s, 1024, 900);
        kit_efx_info(title, &info);
        for (int i = 0; i < info.textures; i++)
            if (kit_efx_texture_image(title, i, &b) == 0) {
                sheet_add(&s, &b);
                kit_bitmap_free(&b);
            }
        sheet_write(&s, argv[2], "efx_title_textures.png");

        sheet_new(&s, 1024, 900);
        KitEfxSprite sp;
        for (int i = 0; i < info.sprites; i++)
            if (kit_efx_sprite(title, i, &sp) == 0)
                for (int f = 0; f < sp.logical_frames && f < 12; f++) {
                    int first;
                    if (kit_efx_sprite_frame(title, i, f, &first, NULL) >= 0 && kit_efx_sprite_image(title, i, first, &b) == 0) {
                        sheet_add(&s, &b);
                        kit_bitmap_free(&b);
                    }
                }
        sheet_write(&s, argv[2], "efx_title_sprite_frames.png");

        sheet_new(&s, 1024, 700);
        int shown = 0;
        for (int fi = 0; fi < count && shown < 24; fi++) {
            kit_efx_info(fi, &info);
            for (int i = 0; i < info.oams && shown < 24; i++) {
                KitEfxOam o;
                kit_efx_oam(fi, i, &o);
                for (int f = 0; f < o.frames && f < 4 && shown < 24; f++)
                    if (kit_efx_oam_image(fi, i, f, -1, &b, NULL, NULL) == 0) {
                        sheet_add(&s, &b);
                        kit_bitmap_free(&b);
                        shown++;
                    }
            }
        }
        sheet_write(&s, argv[2], "efx_oam_sprites.png");

        sheet_new(&s, 1060, 800);
        shown = 0;
        for (int fi = 0; fi < count && shown < 16; fi++) {
            kit_efx_info(fi, &info);
            for (int i = 0; i < info.bg3s && shown < 16; i++)
                if (kit_efx_bg3_image(fi, i, &b) == 0) {
                    sheet_add(&s, &b);
                    kit_bitmap_free(&b);
                    shown++;
                }
        }
        sheet_write(&s, argv[2], "efx_bg3_screens.png");
    }

    /* a second open: everything reloads, the same answers */
    {
        static const unsigned char junk[1024];
        CHECK(kit_open_memory(junk, sizeof junk) != 0, "bad open fails");
        CHECK(kit_efx_count() == -1 && kit_efx_bytes(title, NULL) == NULL, "no EFX after a failed open");
        CHECK(kit_open(argv[1]) == 0, "reopen");
        KitBitmap b;
        CHECK(kit_efx_count() == count && kit_efx_find("effect/common/c_all_title.efx") == title, "after a second open");
        CHECK(kit_efx_name_count(title) > 0 && kit_efx_texture_image(title, 0, &b) == 0, "decode after a second open");
        kit_bitmap_free(&b);
    }

    for (int k = 0; k < mine_n; k++)
        free(mine[k]);
    free(mine);
    printf("kit_efx_test: %d checks, %d failures\n", checks, failures);
    return failures ? 1 : 0;
}
