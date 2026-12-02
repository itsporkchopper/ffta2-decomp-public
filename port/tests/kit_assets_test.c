/* The kit's asset catalog (port/kit/kit_assets.c) against
 * tools/native/kit_assets_oracle.py: every UI texture with every palette
 * bank and rectangle, every name, every .tex, node picture, hidden-place
 * patch and area picture, palette file, SpriteFrame frame, the menu
 * colours, the status icon table and the asset counts; then bad arguments.
 *
 *   kit_assets_test ORACLE.txt ROM            check everything
 *   kit_assets_test ORACLE.txt ROM truncate   the same ROM with the files
 *                                             of the oracle's "size" lines
 *                                             shortened in pc.idx: every
 *                                             decoder must fail cleanly
 *
 * The truncated run is a separate process: decoded images are cached for
 * the life of the process (one ROM). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "art.h"
#include "kit.h"
#include "kit_assets.h"
#include "romfs.h"

/* kit.c calls kit_text_install_inline_graphics (port/kit/kit_text.c). This
 * test links only the asset catalog and the pure port/ui files it needs,
 * not kit_text.c (which pulls kit_anim.c and the text layout), so the hook
 * is a no-op here. */
void kit_text_install_inline_graphics(void) {}

static int failures, checks;

#define CHECK(cond, ...)                                    \
    do {                                                    \
        checks++;                                           \
        if (!(cond)) {                                      \
            failures++;                                     \
            if (failures <= 40) {                           \
                fprintf(stderr, "FAIL %s:%d: ", __FILE__, __LINE__); \
                fprintf(stderr, __VA_ARGS__);               \
                fputc('\n', stderr);                        \
            }                                               \
        }                                                   \
    } while (0)

/* ------------------------------------------------------------ SHA-1 */

typedef struct {
    unsigned int h[5];
    unsigned char buf[64];
    unsigned long long len;
} Sha1;

static unsigned int rol(unsigned int v, int n) { return v << n | v >> (32 - n); }

static void sha1_block(Sha1 *s, const unsigned char *p)
{
    unsigned int w[80], a = s->h[0], b = s->h[1], c = s->h[2], d = s->h[3], e = s->h[4];
    for (int i = 0; i < 16; i++)
        w[i] = (unsigned int)p[4 * i] << 24 | p[4 * i + 1] << 16 | p[4 * i + 2] << 8 | p[4 * i + 3];
    for (int i = 16; i < 80; i++)
        w[i] = rol(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
    for (int i = 0; i < 80; i++) {
        unsigned int f, k;
        if (i < 20) f = (b & c) | (~b & d), k = 0x5a827999;
        else if (i < 40) f = b ^ c ^ d, k = 0x6ed9eba1;
        else if (i < 60) f = (b & c) | (b & d) | (c & d), k = 0x8f1bbcdc;
        else f = b ^ c ^ d, k = 0xca62c1d6;
        unsigned int t = rol(a, 5) + f + e + k + w[i];
        e = d, d = c, c = rol(b, 30), b = a, a = t;
    }
    s->h[0] += a, s->h[1] += b, s->h[2] += c, s->h[3] += d, s->h[4] += e;
}

static void sha1_init(Sha1 *s)
{
    static const unsigned int h[5] = {0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476, 0xc3d2e1f0};
    memcpy(s->h, h, sizeof h);
    s->len = 0;
}

static void sha1_add(Sha1 *s, const unsigned char *p, size_t n)
{
    for (size_t i = 0; i < n; i++) {
        s->buf[s->len++ % 64] = p[i];
        if (s->len % 64 == 0)
            sha1_block(s, s->buf);
    }
}

static void sha1_hex(Sha1 *s, char out[41])
{
    unsigned long long bits = s->len * 8;
    unsigned char one = 0x80, zero = 0;
    sha1_add(s, &one, 1);
    while (s->len % 64 != 56)
        sha1_add(s, &zero, 1);
    for (int i = 7; i >= 0; i--) {
        unsigned char b = (unsigned char)(bits >> (8 * i));
        sha1_add(s, &b, 1);
    }
    for (int i = 0; i < 5; i++)
        snprintf(out + 8 * i, 9, "%08x", s->h[i]);
}

/* SHA-1 of N pixels' R G B A bytes. */
static void pixels_sha(const unsigned int *px, long n, char out[41])
{
    Sha1 s;
    sha1_init(&s);
    for (long i = 0; i < n; i++) {
        unsigned char b[4] = {(unsigned char)px[i], (unsigned char)(px[i] >> 8), (unsigned char)(px[i] >> 16),
                              (unsigned char)(px[i] >> 24)};
        sha1_add(&s, b, 4);
    }
    sha1_hex(&s, out);
}

static void image_sha(const UiImage *img, char out[41]) { pixels_sha(img->px, (long)img->w * img->h, out); }

static int zero_image(const UiImage *img) { return img->w == 0 && img->h == 0 && img->px == NULL; }
static int zero_rect(UiRect r) { return r.x == 0 && r.y == 0 && r.w == 0 && r.h == 0; }

/* ------------------------------------------------------------ oracle */

enum { MAX_TEX = 512, MAX_NAMES = 256 };

static struct {
    int banks_seen[MAX_TEX];
    int rects_seen[MAX_TEX];
    int unnamed[MAX_TEX];
    int count;
    char names[MAX_NAMES][32];
    int name_local[MAX_NAMES];
    int nnames;
    int face, unit, item, colors, status;
    int sprite_frames;
    int nodes, patches, areas, memtex, plts;
} want;

static char *read_text(const char *path)
{
    FILE *f = fopen(path, "rb");
    if (!f)
        return NULL;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *s = malloc((size_t)n + 1);
    if (s && fread(s, 1, (size_t)n, f) != (size_t)n) {
        free(s);
        s = NULL;
    }
    if (s)
        s[n] = 0;
    fclose(f);
    return s;
}


static void check_line(const char *line)
{
    char kind[16], a[64], b[64], sha[48], got[41];
    int i, k, x, y, w, h, v[8];
    if (sscanf(line, "%15s", kind) != 1)
        return;
    if (!strcmp(kind, "tex")) {
        char id[32];
        KitTextureInfo t;
        if (sscanf(line, "tex %d %31s %d %d %d %d %d %d %d %d", &i, id, &w, &h, &v[0], &v[1], &v[2], &v[3], &v[4],
                   &v[5]) != 10)
            return;
        want.count = i + 1;
        CHECK(kit_texture_info(i, &t) == 0, "texture %d info", i);
        char mine[32];
        if (t.sub < 0)
            snprintf(mine, sizeof mine, "%d", t.slot);
        else
            snprintf(mine, sizeof mine, "%d.%d", t.slot, t.sub);
        CHECK(!strcmp(mine, id), "texture %d ref %s, want %s", i, mine, id);
        CHECK(t.w == w && t.h == h && t.format == v[0] && t.gx == v[1] && t.rects == v[2] && t.palette_bytes == v[3] &&
                  t.banks == v[4] && (int)t.size == v[5],
              "texture %d header", i);
        CHECK(kit_texture_at(t.slot, t.sub) == i, "texture %d by ref", i);
    } else if (!strcmp(kind, "rect")) {
        UiRect r;
        if (sscanf(line, "rect %d %d %d %d %d %d", &i, &k, &x, &y, &w, &h) != 6)
            return;
        CHECK(kit_texture_rect(i, k, &r) == 0 && r.x == x && r.y == y && r.w == w && r.h == h, "texture %d rect %d", i,
              k);
        if (i < MAX_TEX)
            want.rects_seen[i]++;
    } else if (!strcmp(kind, "bank")) {
        UiImage img;
        if (sscanf(line, "bank %d %d %47s", &i, &k, sha) != 3)
            return;
        int ok = kit_texture_image(i, k, &img) == 0;
        CHECK(ok, "texture %d bank %d", i, k);
        if (ok) {
            image_sha(&img, got);
            CHECK(!strcmp(got, sha), "texture %d bank %d pixels", i, k);
        }
        if (i < MAX_TEX)
            want.banks_seen[i]++;
    } else if (!strcmp(kind, "name")) {
        if (sscanf(line, "name %63s %d", a, &k) != 2 || want.nnames >= MAX_NAMES)
            return;
        snprintf(want.names[want.nnames], sizeof want.names[0], "%s", a);
        want.name_local[want.nnames++] = k;
        CHECK(kit_texture_name_localized(a) == k, "name %s localized", a);
    } else if (!strcmp(kind, "find")) {
        if (sscanf(line, "find %63s %d %d", a, &k, &i) != 3)
            return;
        CHECK(kit_texture_find(a, k) == i, "find %s lang %d: %d, want %d", a, k, kit_texture_find(a, k), i);
        UiImage img, ref;
        CHECK(kit_texture_lang(a, k, 0, &img) == 0 && kit_texture_image(i, 0, &ref) == 0 && img.px == ref.px,
              "texture %s lang %d", a, k);
        if (k == 0) {
            /* art.c loads "us": the same pixels */
            UiImage art;
            int ok = art_ui_texture(a, &art) == 0 && art.w == ref.w && art.h == ref.h &&
                     !memcmp(art.px, ref.px, (size_t)art.w * art.h * sizeof *art.px);
            CHECK(ok, "art_ui_texture(%s) differs from the kit's", a);
        }
    } else if (!strcmp(kind, "unnamed")) {
        if (sscanf(line, "unnamed %d", &i) == 1 && i < MAX_TEX)
            want.unnamed[i] = 1;
    } else if (!strcmp(kind, "color")) {
        unsigned int rgba, mine;
        if (sscanf(line, "color %d %x", &i, &rgba) != 2)
            return;
        CHECK(kit_menu_color(i, &mine) == 0 && mine == rgba, "menu colour %d", i);
        want.colors = i + 1;
    } else if (!strcmp(kind, "memtex")) {
        KitMemTexInfo m;
        UiImage img;
        if (sscanf(line, "memtex %63s %d %d %d %d %d %d %d %47s", a, &w, &h, &v[0], &v[1], &v[2], &v[3], &v[4], sha) !=
            9)
            return;
        CHECK(kit_memtex_info(a, &m) == 0 && m.w == w && m.h == h && m.format == v[0] && m.gx == v[1] &&
                  m.palette_bytes == v[2] && (int)m.palette_offset == v[3] && (int)m.size == v[4],
              "memtex %s header", a);
        int ok = kit_memtex(a, &img) == 0;
        CHECK(ok, "memtex %s", a);
        if (ok) {
            image_sha(&img, got);
            CHECK(!strcmp(got, sha), "memtex %s pixels", a);
        }
        int listed = 0;
        for (int j = 0; j < kit_memtex_path_count(); j++)
            listed |= !strcmp(kit_memtex_path(j), a);
        CHECK(listed, "memtex %s not in kit_memtex_path", a);
        want.memtex++;
    } else if (!strcmp(kind, "node")) {
        UiImage img;
        if (sscanf(line, "node %d %47s", &i, sha) != 2)
            return;
        int ok = kit_node_gra(i, &img) == 0;
        CHECK(ok, "node_gra %d", i);
        if (ok) {
            image_sha(&img, got);
            CHECK(!strcmp(got, sha) && img.w == 32 && img.h == 48, "node_gra %d pixels", i);
        }
        want.nodes = i + 1;
    } else if (!strcmp(kind, "patch")) {
        KitMapPatch p;
        UiImage img;
        int node, area;
        if (sscanf(line, "patch %d %d %d %d %d %d %47s", &node, &area, &x, &y, &w, &h, sha) != 7)
            return;
        CHECK(kit_worldmap_patch_node(want.patches) == node, "patch %d node", want.patches);
        int ok = kit_worldmap_patch(node, &p, &img) == 0;
        CHECK(ok && p.node == node && p.area == area && p.rect.x == x && p.rect.y == y && p.rect.w == w &&
                  p.rect.h == h && img.w == w && img.h == h,
              "patch %d", node);
        if (ok) {
            image_sha(&img, got);
            CHECK(!strcmp(got, sha), "patch %d pixels", node);
        }
        CHECK(kit_worldmap_node_area(node) == area, "node %d area", node);
        want.patches++;
    } else if (!strcmp(kind, "area")) {
        UiImage img;
        unsigned int mask;
        if (sscanf(line, "area %d %x %47s", &i, &mask, sha) != 3)
            return;
        int ok = kit_worldmap_area(i, mask, &img) == 0;
        CHECK(ok, "area %d mask %x", i, mask);
        if (ok) {
            image_sha(&img, got);
            CHECK(!strcmp(got, sha), "area %d mask %x pixels", i, mask);
        }
        want.areas++;
    } else if (!strcmp(kind, "plt")) {
        unsigned int rgba[512];
        int n;
        if (sscanf(line, "plt %63s %d %47s", a, &k, sha) != 3)
            return;
        CHECK(kit_palette_file(a, rgba, 512, &n) == 0 && n == k && n <= 512, "palette %s count", a);
        if (n == k && n <= 512) {
            pixels_sha(rgba, n, got);
            CHECK(!strcmp(got, sha), "palette %s colours", a);
        }
        int listed = 0;
        for (int j = 0; j < kit_palette_path_count(); j++)
            listed |= !strcmp(kit_palette_path(j), a);
        CHECK(listed, "palette %s not in kit_palette_path", a);
        want.plts++;
    } else if (!strcmp(kind, "sprite")) {
        if (sscanf(line, "sprite %63s %d", a, &k) != 2)
            return;
        CHECK(kit_cel_count(a) == k, "sprite %s frame count", a);
        int listed = 0;
        for (int j = 0; j < kit_cel_path_count(); j++)
            listed |= !strcmp(kit_cel_path(j), a);
        CHECK(listed, "sprite %s not in kit_cel_path", a);
    } else if (!strcmp(kind, "frame")) {
        KitCel f;
        UiImage img;
        if (sscanf(line, "frame %63s %d %63s %d %d %d %d %d %d %d %47s", a, &i, b, &v[0], &v[1], &x, &y, &v[2], &w, &h,
                   sha) != 11)
            return;
        int ok = kit_cel(a, i, strcmp(b, "-") ? b : NULL, &f, &img) == 0;
        CHECK(ok && f.id == v[0] && f.quads == v[1] && f.x == x && f.y == y && f.kind == v[2] && img.w == w &&
                  img.h == h,
              "sprite %s frame %d (%s)", a, i, b);
        if (ok) {
            image_sha(&img, got);
            CHECK(!strcmp(got, sha), "sprite %s frame %d (%s) pixels", a, i, b);
        }
        want.sprite_frames++;
    } else if (!strcmp(kind, "status")) {
        int flag, rect, sel, f, r, bank;
        if (sscanf(line, "status %d %d %d %d", &i, &flag, &rect, &sel) != 4)
            return;
        CHECK(kit_status_icon_row(i, &f, &r, &bank) == 0 && f == flag && r == rect && bank == (sel != 0),
              "status row %d", i);
        UiImage img;
        UiRect rr;
        CHECK(kit_status_icon_image(rect, bank, &img, &rr) == 0 && rr.w == 16 && rr.h == 16, "status icon %d", rect);
        want.status = i + 1;
    } else if (!strcmp(kind, "count")) {
        if (sscanf(line, "count %63s %d", a, &k) != 2)
            return;
        if (!strcmp(a, "face"))
            want.face = k;
        else if (!strcmp(a, "unit"))
            want.unit = k;
        else if (!strcmp(a, "item"))
            want.item = k;
    } else if (!strcmp(kind, "unitimg")) {
        if (sscanf(line, "unitimg %d %d", &i, &k) != 2)
            return;
        CHECK(kit_unit_image_count(i) == k, "unit entry %d image count", i);
    }
}

/* ------------------------------------------------- catalog-wide checks */

static void check_catalog(void)
{
    CHECK(kit_texture_count() == want.count, "texture count %d, want %d", kit_texture_count(), want.count);
    int unnamed = 0;
    for (int i = 0; i < want.count && i < MAX_TEX; i++) {
        KitTextureInfo t;
        kit_texture_info(i, &t);
        CHECK(want.rects_seen[i] == t.rects, "texture %d: %d rects checked of %d", i, want.rects_seen[i], t.rects);
        UiRect r;
        CHECK(kit_texture_rect(i, t.rects, &r) != 0 && zero_rect(r), "texture %d rect past the last", i);
        /* every bank the oracle lists decodes, and no other */
        int ok = 0;
        UiImage img;
        for (int b = 0; b < t.banks; b++)
            ok += kit_texture_image(i, b, &img) == 0;
        CHECK(ok == want.banks_seen[i], "texture %d: %d banks decode, oracle %d", i, ok, want.banks_seen[i]);
        CHECK(kit_texture_image(i, t.banks, &img) != 0 && zero_image(&img), "texture %d bank past the last", i);
        int lang;
        const char *label = kit_texture_label(i, &lang);
        CHECK((label == NULL) == want.unnamed[i], "texture %d label %s", i, label ? label : "(none)");
        if (label)
            CHECK(kit_texture_find(label, lang < 0 ? 0 : lang) == i, "texture %d label %s finds it", i, label);
        unnamed += !label;
    }
    printf("textures: %d (%d named, %d unnamed)\n", want.count, want.count - unnamed, unnamed);

    /* the kit's name table is the oracle's set */
    CHECK(kit_texture_name_count() == want.nnames, "name count %d, want %d", kit_texture_name_count(), want.nnames);
    for (int j = 0; j < want.nnames; j++) {
        int found = 0;
        for (int i = 0; i < kit_texture_name_count(); i++)
            found |= !strcmp(kit_texture_name(i), want.names[j]);
        CHECK(found, "name %s missing from the kit's table", want.names[j]);
    }

    CHECK(kit_menu_color_count() == want.colors, "menu colour count");
    CHECK(kit_node_gra_count() == want.nodes, "node_gra count");
    CHECK(kit_worldmap_patch_count() == want.patches, "patch count");
    CHECK(kit_memtex_path_count() == want.memtex, "memtex path count");
    CHECK(kit_palette_path_count() == want.plts, "palette path count");
    CHECK(kit_status_icon_count() == want.status, "status rows");

    /* UnitActor_GetStatusIconIndex's flag 0x15 counter rule */
    int f, r, bank;
    for (int i = 0; i < kit_status_icon_count(); i++) {
        kit_status_icon_row(i, &f, &r, &bank);
        if (f == 0x15) {
            CHECK(kit_status_icon_for_flag(0x15, 0, &bank) == r + 2 && kit_status_icon_for_flag(0x15, 1, &bank) == r + 2 &&
                      kit_status_icon_for_flag(0x15, 2, &bank) == r + 1 && kit_status_icon_for_flag(0x15, 3, &bank) == r,
                  "status flag 0x15 counters");
            break;
        }
        int first = 1;
        for (int j = 0; j < i; j++) {
            int f2, r2, b2;
            kit_status_icon_row(j, &f2, &r2, &b2);
            first &= f2 != f;
        }
        if (first)
            CHECK(kit_status_icon_for_flag(f, 0, &bank) == r, "status flag 0x%x", f);
    }
    CHECK(kit_status_icon_for_flag(0x49, 0, &bank) == -1 && bank == 0, "status end marker");
    CHECK(kit_status_icon_for_flag(0, 0, &bank) == -1, "status unknown flag");

    /* named rects: inside their texture, with a palette bank it has */
    int named = 0;
    for (int fam = 0; fam < KIT_DIGITSET_COUNT; fam++) {
        int t = kit_texture_find(kit_digit_texture(fam), KIT_LANG_US);
        KitTextureInfo ti;
        CHECK(t >= 0 && kit_texture_info(t, &ti) == 0 && kit_digit_base(fam) + 9 < ti.rects, "digits %d", fam);
        UiRect first = {0};
        for (int d = 0; d < 10; d++) {
            UiImage img;
            UiRect rr, want_r;
            int ok = kit_digit_image(fam, d, 0, &img, &rr) == 0;
            kit_texture_rect(t, kit_digit_base(fam) + d, &want_r);
            CHECK(ok && !memcmp(&rr, &want_r, sizeof rr) && rr.w > 0 && rr.h > 0, "digit %d of family %d", d, fam);
            if (d == 0)
                first = rr;
            /* one glyph size a family */
            CHECK(rr.w == first.w && rr.h == first.h, "digit %d of family %d size", d, fam);
            named++;
        }
    }
    for (int icon = 0; icon < KIT_ICON_COUNT; icon++) {
        const char *tex;
        int rect;
        UiImage img;
        UiRect rr;
        KitTextureInfo ti;
        CHECK(kit_icon(icon, &tex, &rect, &bank) == 0, "icon %d", icon);
        int t = kit_texture_find(tex, KIT_LANG_US);
        CHECK(t >= 0 && kit_texture_info(t, &ti) == 0 && rect < ti.rects && bank < ti.banks, "icon %d in %s", icon, tex);
        CHECK(kit_icon_image(icon, &img, &rr) == 0 && rr.w > 0 && rr.h > 0 && rr.x + rr.w <= img.w &&
                  rr.y + rr.h <= img.h,
              "icon %d image", icon);
        UiImage bank_img;
        CHECK(kit_texture_image(t, bank, &bank_img) == 0 && bank_img.px == img.px, "icon %d bank %d image", icon, bank);
        named++;
    }
    KitTextureInfo shop, tabs;
    kit_texture_info(kit_texture_find("shop_menu", KIT_LANG_US), &shop);
    kit_texture_info(kit_texture_find("Hensei_Item_Tab", KIT_LANG_US), &tabs);
    for (int c = 1; c <= 8; c++) {
        int sel = kit_shop_tab_rect(c, 1), un = kit_shop_tab_rect(c, 0);
        UiRect rs, ru;
        int t = kit_texture_find("shop_menu", KIT_LANG_US);
        CHECK(sel >= 0 && un == sel + 1 && un < shop.rects && kit_texture_rect(t, sel, &rs) == 0 &&
                  kit_texture_rect(t, un, &ru) == 0 && rs.w == ru.w && rs.h > ru.h,
              "shop tab %d (selected taller)", c);
        int at = kit_bank_tab_rect(c - 1, 1), it = kit_bank_tab_rect(c - 1, 0);
        CHECK(at >= 0 && it == at + 1 && it < tabs.rects, "bank tab %d", c - 1);
    }
    CHECK(kit_shop_tab_rect(0, 1) == -1 && kit_shop_tab_rect(9, 0) == -1 && kit_bank_tab_rect(-1, 0) == -1 &&
              kit_bank_tab_rect(8, 1) == -1,
          "tab bounds");
    printf("named rects: %d (digits and icons)\n", named);

    /* counts */
    UiImage img;
    CHECK(kit_face_count() == want.face, "face count %d, want %d", kit_face_count(), want.face);
    int faces = 0;
    for (int i = 1; i <= kit_face_count(); i++)
        faces += art_face(i, &img) == 0;
    CHECK(faces == want.face, "%d of %d faces load", faces, want.face);
    CHECK(art_face(0, &img) != 0 && art_face(kit_face_count() + 1, &img) != 0, "faces past the range");
    CHECK(kit_unit_entry_count() == want.unit, "unit entry count");
    int units = 0, unit_images = 0;
    for (int e = 0; e < kit_unit_entry_count(); e++) {
        int n = kit_unit_image_count(e);
        for (int k = 0; k < n; k++)
            unit_images += art_unit_image(e, k, &img) == 0;
        units += n;
        CHECK(n == 5 || art_unit_image(e, n, &img) != 0, "unit %d image past its count", e);
    }
    CHECK(unit_images == units, "%d of %d unit images load", unit_images, units);
    CHECK(kit_unit_image_count(-1) == 0 && kit_unit_image_count(kit_unit_entry_count()) == 0, "unit count bounds");
    CHECK(kit_item_icon_count() == want.item, "item icon count");
    int items = 0;
    for (int i = 0; i < kit_item_icon_count(); i++)
        items += art_item_icon(i, &img) == 0;
    CHECK(items == want.item, "%d of %d item icons load", items, want.item);
    printf("counts: faces %d, unit entries %d (%d images), item icons %d\n", want.face, want.unit, units, want.item);
    printf("memtex %d, node pictures %d, patches %d, area pictures %d, palettes %d, sprite frames %d, menu colours %d, "
           "status rows %d\n",
           want.memtex, want.nodes, want.patches, want.areas, want.plts, want.sprite_frames, want.colors, want.status);
}

/* ---------------------------------------------------- bad arguments */

static void check_bad_arguments(void)
{
    UiImage img = {1, 1, (const unsigned int *)&img};
    UiRect r = {1, 1, 1, 1};
    KitTextureInfo ti;
    KitMemTexInfo mi;
    KitMapPatch mp;
    KitCel sf;
    unsigned int rgba = 1;
    int n = 1, a = 1, b = 1, c = 1;
    const char *s = "x";

    CHECK(kit_lang_code(-1) == NULL && kit_lang_code(KIT_LANG_COUNT) == NULL, "lang code bounds");
    CHECK(kit_texture_name(-1) == NULL && kit_texture_name(kit_texture_name_count()) == NULL, "name bounds");
    CHECK(!kit_texture_name_localized(NULL) && !kit_texture_name_localized("win_sys_1"), "localized");
    CHECK(kit_texture_info(-1, &ti) != 0 && ti.w == 0 && ti.size == 0, "info -1");
    CHECK(kit_texture_info(kit_texture_count(), &ti) != 0 && ti.w == 0, "info past");
    CHECK(kit_texture_info(0, NULL) != 0, "info NULL");
    CHECK(kit_texture_find(NULL, 0) == -1 && kit_texture_find("", 0) == -1, "find empty");
    CHECK(kit_texture_find("win_sys_1", -1) == -1 && kit_texture_find("win_sys_1", KIT_LANG_COUNT) == -1, "find lang");
    CHECK(kit_texture_find("../x", 0) == -1 && kit_texture_find("a_name_far_too_long_for_it", 0) == -1, "find bad");
    CHECK(kit_texture_find("no_such_texture", 0) == -1, "find missing");
    CHECK(kit_texture_at(-1, -1) == -1 && kit_texture_at(1 << 30, 0) == -1, "at bounds");
    CHECK(kit_texture_label(-1, &n) == NULL && n == -1, "label bounds");
    CHECK(kit_texture_rect(0, -1, &r) != 0 && zero_rect(r), "rect -1");
    CHECK(kit_texture_rect(-1, 0, &r) != 0 && zero_rect(r), "rect tex -1");
    CHECK(kit_texture_rect(0, 0, NULL) != 0, "rect NULL");
    img = (UiImage){1, 1, NULL};
    CHECK(kit_texture_image(0, -1, &img) != 0 && zero_image(&img), "image bank -1");
    img = (UiImage){1, 1, NULL};
    CHECK(kit_texture_image(-1, 0, &img) != 0 && zero_image(&img), "image tex -1");
    CHECK(kit_texture_image(0, 0, NULL) != 0, "image NULL");
    img = (UiImage){1, 1, NULL};
    CHECK(kit_texture_lang("no_such_texture", 0, 0, &img) != 0 && zero_image(&img), "lang missing");

    CHECK(kit_menu_color(-1, &rgba) != 0 && rgba == 0, "colour -1");
    rgba = 1;
    CHECK(kit_menu_color(kit_menu_color_count(), &rgba) != 0 && rgba == 0, "colour past");
    CHECK(kit_menu_color(0, NULL) != 0, "colour NULL");

    mi.w = 1;
    CHECK(kit_memtex_info(NULL, &mi) != 0 && mi.w == 0, "memtex info NULL path");
    mi.w = 1;
    CHECK(kit_memtex_info("worldmap/00.tex", &mi) != 0 && mi.w == 0, "memtex area 0");
    CHECK(kit_memtex_info("worldmap/01.tex", NULL) != 0, "memtex info NULL");
    img = (UiImage){1, 1, NULL};
    CHECK(kit_memtex("no/such.tex", &img) != 0 && zero_image(&img), "memtex missing");
    img = (UiImage){1, 1, NULL};
    /* a file that is not a .tex: a UI texture's header reads as a bad one */
    CHECK(kit_memtex("menu/dst_bin/win_sys_1_dst.bin", &img) != 0 && zero_image(&img), "memtex not a tex");
    CHECK(kit_memtex("worldmap/01.tex", NULL) != 0, "memtex NULL");
    CHECK(kit_memtex_path(-1) == NULL && kit_memtex_path(kit_memtex_path_count()) == NULL, "memtex path bounds");

    img = (UiImage){1, 1, NULL};
    CHECK(kit_node_gra(-1, &img) != 0 && zero_image(&img), "node -1");
    img = (UiImage){1, 1, NULL};
    CHECK(kit_node_gra(kit_node_gra_count(), &img) != 0 && zero_image(&img), "node past");
    CHECK(kit_node_gra(0, NULL) != 0, "node NULL");
    CHECK(kit_worldmap_patch_node(-1) == -1 && kit_worldmap_patch_node(kit_worldmap_patch_count()) == -1,
          "patch node bounds");
    mp.node = 1;
    img = (UiImage){1, 1, NULL};
    /* node 0 is not hidden */
    CHECK(kit_worldmap_patch(0, &mp, &img) != 0 && zero_image(&img) && mp.node == 0 && zero_rect(mp.rect), "patch 0");
    CHECK(kit_worldmap_patch(kit_worldmap_patch_node(0), NULL, &img) != 0 && zero_image(&img), "patch NULL info");
    for (int area = -1; area <= KIT_WORLDMAP_AREAS; area += KIT_WORLDMAP_AREAS + 1) {
        img = (UiImage){1, 1, NULL};
        CHECK(kit_worldmap_area(area, 0, &img) != 0 && zero_image(&img), "area %d", area);
    }
    img = (UiImage){1, 1, NULL};
    CHECK(kit_worldmap_area(0, 0, &img) != 0 && zero_image(&img), "area 0 has no picture");
    CHECK(kit_worldmap_area(1, 0, NULL) != 0, "area NULL");
    CHECK(kit_worldmap_node_area(-1) == -1 && kit_worldmap_node_area(1000) == -1, "node area bounds");

    unsigned int pal[4] = {1, 1, 1, 1};
    CHECK(kit_palette_file("no/such.plt", pal, 4, &n) != 0 && n == 0 && pal[0] == 0, "palette missing");
    CHECK(kit_palette_file("worldmap/s_01.plt", pal, 4, NULL) != 0, "palette NULL count");
    CHECK(kit_palette_file("worldmap/s_01.plt", NULL, 4, &n) != 0 && n == 0, "palette NULL colours");
    CHECK(kit_palette_file("worldmap/s_01.plt", NULL, 0, &n) == 0 && n == 32, "palette count only");
    CHECK(kit_palette_file("worldmap/s_01.plt", pal, 2, &n) == 0 && n == 32 && pal[2] == 0, "palette MAX respected");
    CHECK(kit_palette_path(-1) == NULL && kit_palette_path(kit_palette_path_count()) == NULL, "palette path bounds");

    CHECK(kit_cel_count(NULL) == 0 && kit_cel_count("no/such.bin") == 0, "sprite count missing");
    sf.id = 1;
    img = (UiImage){1, 1, NULL};
    CHECK(kit_cel("battle/nadircursor.bin", -1, NULL, &sf, &img) != 0 && zero_image(&img) && sf.id == 0,
          "frame -1");
    img = (UiImage){1, 1, NULL};
    CHECK(kit_cel("battle/nadircursor.bin", 6, NULL, &sf, &img) != 0 && zero_image(&img), "frame past");
    img = (UiImage){1, 1, NULL};
    CHECK(kit_cel("battle/nadircursor.bin", 0, "no/such.bin", &sf, &img) != 0 && zero_image(&img),
          "frame palette missing");
    CHECK(kit_cel("battle/nadircursor.bin", 0, NULL, NULL, &img) != 0, "frame NULL info");
    CHECK(kit_cel("battle/nadircursor.bin", 0, NULL, &sf, NULL) != 0, "frame NULL image");
    CHECK(kit_cel_path(-1) == NULL && kit_cel_path(kit_cel_path_count()) == NULL, "sprite path bounds");

    CHECK(kit_digit_texture(-1) == NULL && kit_digit_base(KIT_DIGITSET_COUNT) == -1, "digit family bounds");
    img = (UiImage){1, 1, NULL};
    r = (UiRect){1, 1, 1, 1};
    CHECK(kit_digit_image(0, 10, 0, &img, &r) != 0 && zero_image(&img) && zero_rect(r), "digit 10");
    r = (UiRect){1, 1, 1, 1};
    CHECK(kit_digit_image(KIT_DIGITSET_COUNT, 0, 0, &img, &r) != 0 && zero_rect(r), "digit family past");
    CHECK(kit_digit_image(0, 0, 0, NULL, &r) != 0 && zero_rect(r), "digit NULL image");
    img = (UiImage){1, 1, NULL};
    r = (UiRect){1, 1, 1, 1};
    CHECK(kit_digit_image(0, 0, -1, &img, &r) != 0 && zero_image(&img) && zero_rect(r), "digit bank -1");
    CHECK(kit_digit_image(0, 0, 1000, &img, &r) != 0 && zero_image(&img) && zero_rect(r), "digit bank past");
    CHECK(kit_digit_image(KIT_DIGITSET_FIGURE, 0, 3, &img, &r) == 0, "digit com_figure bank 3");
    CHECK(kit_icon(-1, &s, &a, &b) != 0 && s == NULL && a == 0 && b == 0, "icon -1");
    CHECK(kit_icon(0, NULL, &a, &b) != 0, "icon NULL");
    r = (UiRect){1, 1, 1, 1};
    CHECK(kit_icon_image(KIT_ICON_COUNT, &img, &r) != 0 && zero_image(&img) && zero_rect(r), "icon image past");
    a = b = c = 1;
    CHECK(kit_status_icon_row(-1, &a, &b, &c) != 0 && a == 0 && b == 0 && c == 0, "status row -1");
    CHECK(kit_status_icon_row(kit_status_icon_count(), &a, &b, &c) != 0, "status row past");
    CHECK(kit_status_icon_row(0, NULL, &b, &c) != 0, "status row NULL");
    r = (UiRect){1, 1, 1, 1};
    CHECK(kit_status_icon_image(22, 0, &img, &r) != 0 && zero_rect(r) && zero_image(&img), "status rect 22");
    CHECK(kit_status_icon_image(0, 2, &img, &r) != 0 && zero_rect(r), "status bank 2");
}

/* ------------------------------------------------------- truncation */

static unsigned int rd32(const unsigned char *p) { return p[0] | p[1] << 8 | p[2] << 16 | (unsigned int)p[3] << 24; }
static void wr32(unsigned char *p, unsigned int v)
{
    p[0] = (unsigned char)v, p[1] = (unsigned char)(v >> 8), p[2] = (unsigned char)(v >> 16), p[3] = (unsigned char)(v >> 24);
}

/* New size of each truncated file and what the catalog must then say. */
static unsigned int cut(const char *path)
{
    static const struct {
        const char *path;
        unsigned int size;
    } t[] = {
        {"worldmap/01.tex", 0x20},                    /* texels run past the file */
        {"auction/Auc_Tip.tex", 8},                   /* shorter than the header */
        {"worldmap/node_gra.bin", 0x810 * 3 + 0x404}, /* three whole records */
        {"worldmap/s_01.plt", 8},                     /* four colours */
        {"battle/nadircursor.bin", 0x100},            /* the layout past the file */
        {"menu/dst_bin/menu_color.bin", 8},           /* four colours */
        {"menu/dst_bin/status_icon_dst.bin", 0x100},  /* no longer a UI texture */
        {"menu/dst_bin/us/shop_menu_dst.bin", 0x400},
        {"worldmap/kakusi/node035.bin", 12},          /* rows past the file */
        {"battle/arrow_card/card.bin", 0x150},        /* the frame table past the file */
    };
    for (size_t i = 0; i < sizeof t / sizeof t[0]; i++)
        if (!strcmp(t[i].path, path))
            return t[i].size;
    return 0;
}

static void check_truncated(void)
{
    UiImage img;
    KitMapPatch mp;
    KitCel sf;
    KitMemTexInfo mi;
    unsigned int pal[64], rgba;
    int n;
    CHECK(kit_texture_count() == want.count - 2, "truncated: %d textures, want %d", kit_texture_count(), want.count - 2);
    CHECK(kit_texture_find("status_icon", 0) == -1 && kit_texture_find("shop_menu", KIT_LANG_US) == -1 &&
              kit_texture_find("shop_menu", KIT_LANG_DE) >= 0,
          "truncated textures not found");
    CHECK(kit_status_icon_image(0, 0, &img, &(UiRect){0}) != 0 && zero_image(&img), "truncated status icon");
    CHECK(kit_memtex_info("worldmap/01.tex", &mi) != 0 && mi.w == 0, "truncated area tex info");
    CHECK(kit_memtex("worldmap/01.tex", &img) != 0 && zero_image(&img), "truncated area tex");
    CHECK(kit_worldmap_area(1, ~0u, &img) != 0 && zero_image(&img), "truncated area picture");
    CHECK(kit_memtex("auction/Auc_Tip.tex", &img) != 0 && zero_image(&img), "truncated auction tex");
    CHECK(kit_memtex("worldmap/02.tex", &img) == 0, "untouched tex still loads");
    CHECK(kit_node_gra_count() == 3 && kit_node_gra(2, &img) == 0 && kit_node_gra(3, &img) != 0 && zero_image(&img),
          "truncated node_gra");
    CHECK(kit_palette_file("worldmap/s_01.plt", pal, 64, &n) == 0 && n == 4 && pal[4] == 0, "truncated palette");
    CHECK(kit_cel_count("battle/nadircursor.bin") == 0, "truncated sprite count");
    CHECK(kit_cel("battle/nadircursor.bin", 0, NULL, &sf, &img) != 0 && zero_image(&img),
          "truncated sprite frame");
    CHECK(kit_cel("battle/arrow_card/card.bin", 0, NULL, &sf, &img) != 0 && zero_image(&img),
          "truncated card frame");
    /* a palette from a truncated file: card.bin's header still holds */
    CHECK(kit_cel("battle/arrow_card/arrow01.bin", 0, "battle/nadircursor.bin", &sf, &img) != 0,
          "truncated palette source");
    CHECK(kit_menu_color_count() == 4 && kit_menu_color(3, &rgba) == 0 && kit_menu_color(4, &rgba) != 0 && rgba == 0,
          "truncated menu colours");
    CHECK(kit_worldmap_patch(35, &mp, &img) != 0 && zero_image(&img), "truncated patch");
    CHECK(kit_worldmap_area(kit_worldmap_node_area(35), ~0u, &img) == 0, "area without its truncated patch");
}

/* 16:9: an image drawn at (OX, OY) on the 640 x 360 canvas gives the
 * pixels it gives at (0, 0), moved; with OX + w past 256 or OY + h past
 * 192 the pixels beyond those lines are there too (no DS-screen clip). */
static int covered_x, covered_y;   /* some visible pixel was compared past x 256 / y 192 */

static void check_placement(const char *what, const UiImage *img, int ox, int oy)
{
    static Canvas *a, *b;
    if (!a)
        a = malloc(sizeof *a), b = malloc(sizeof *b);
    if (!a || !b || !img->px) {
        CHECK(0, "placement %s: no image", what);
        return;
    }
    UiRect all = {0, 0, UI_W, UI_H}, src = {0, 0, img->w, img->h};
    canvas_clear(a, UI_RGBA(10, 20, 30, 255));
    canvas_clear(b, UI_RGBA(10, 20, 30, 255));
    canvas_blit(a, all, 0, 0, img, src);
    canvas_blit(b, all, ox, oy, img, src);
    int w = img->w < UI_W - ox ? img->w : UI_W - ox, h = img->h < UI_H - oy ? img->h : UI_H - oy;
    int same = w > 0 && h > 0, past_x = 0, past_y = 0;
    for (int y = 0; same && y < h; y++)
        for (int x = 0; x < w; x++) {
            if (a->px[y][x] != b->px[oy + y][ox + x]) {
                same = 0;
                break;
            }
            /* a visible source pixel compared beyond the DS lines */
            if (img->px[(long)y * img->w + x] >> 24) {
                past_x |= ox + x >= 256;
                past_y |= oy + y >= 192;
            }
        }
    /* the compared region reaches past both lines */
    CHECK(same && ox + w > 256 && oy + h > 192, "placement %s at %d,%d", what, ox, oy);
    covered_x |= past_x, covered_y |= past_y;
}

static void check_canvas(void)
{
    UiImage img;
    UiRect r;
    KitCel cel;
    struct {
        const char *what;
        int ok;
        UiImage img;
    } cases[6];
    int n = 0;
    cases[n].what = "texture 0", cases[n].ok = kit_texture_image(0, 0, &img) == 0, cases[n++].img = img;
    cases[n].what = "area 1", cases[n].ok = kit_worldmap_area(1, 0xffffffffu, &img) == 0, cases[n++].img = img;
    cases[n].what = "memtex 0", cases[n].ok = kit_memtex(kit_memtex_path(0), &img) == 0, cases[n++].img = img;
    cases[n].what = "node 0", cases[n].ok = kit_node_gra(0, &img) == 0, cases[n++].img = img;
    cases[n].what = "cel", cases[n].ok = kit_cel(kit_cel_path(0), 0, NULL, &cel, &img) == 0, cases[n++].img = img;
    cases[n].what = "icon", cases[n].ok = kit_icon_image(KIT_ICON_SCROLL_ARROW, &img, &r) == 0, cases[n++].img = img;
    for (int i = 0; i < n; i++) {
        CHECK(cases[i].ok, "placement %s: load", cases[i].what);
        if (!cases[i].ok)
            continue;
        /* far out (only when the image reaches past y 192 from there) */
        if (160 + cases[i].img.h > 192)
            check_placement(cases[i].what, &cases[i].img, 380, 160);
        /* straddling the DS screen's right and bottom edges */
        check_placement(cases[i].what, &cases[i].img, 256 - cases[i].img.w / 2, 192 - cases[i].img.h / 2);
    }
    CHECK(covered_x && covered_y, "placement: visible pixels compared past x 256 and y 192");
}

int main(int argc, char **argv)
{
    if (argc < 3) {
        fprintf(stderr, "usage: kit_assets_test ORACLE ROM [truncate]\n");
        return 2;
    }
    char *text = read_text(argv[1]);
    if (!text) {
        fprintf(stderr, "cannot read %s\n", argv[1]);
        return 2;
    }
    int truncate = argc > 3 && !strcmp(argv[3], "truncate");
    if (!truncate) {
        if (kit_open(argv[2]) != 0)
            return 2;
        for (char *line = strtok(text, "\n"); line; line = strtok(NULL, "\n"))
            check_line(line);
        check_catalog();
        check_bad_arguments();
        check_canvas();
    } else {
        /* the ROM with each "size" line's file shortened in pc.idx */
        FILE *f = fopen(argv[2], "rb");
        if (!f)
            return 2;
        fseek(f, 0, SEEK_END);
        long size = ftell(f);
        fseek(f, 0, SEEK_SET);
        unsigned char *rom = malloc((size_t)size);
        if (!rom || fread(rom, 1, (size_t)size, f) != (size_t)size)
            return 2;
        fclose(f);
        int cuts = 0;
        for (char *line = strtok(text, "\n"); line; line = strtok(NULL, "\n")) {
            char path[64], field[16];
            long off, bytes;
            int i;
            if (!strncmp(line, "tex ", 4) && sscanf(line, "tex %d", &i) == 1)
                want.count = i + 1;
            if (sscanf(line, "size %63s %15s %ld %ld", path, field, &off, &bytes) != 4)
                continue;
            unsigned int words = cut(path) / 4;
            if (!words || off < 0 || off + 9 > size)
                continue;
            if (!strcmp(field, "bucket")) {
                /* FileEntry.c:5-14, 56-67: size words = (w1 & 0x1ffff) << 6 | a >> 26 */
                unsigned int a = rd32(rom + off), w1 = rd32(rom + off + 4);
                wr32(rom + off, (a & 0x03ffffffu) | (words & 63) << 26);
                wr32(rom + off + 4, (w1 & ~0x1ffffu) | words >> 6);
            } else {
                wr32(rom + off, words);
            }
            cuts++;
        }
        CHECK(cuts == 10, "truncated %d files, want 10", cuts);
        if (kit_open_memory(rom, (unsigned int)size) != 0)
            return 2;
        check_truncated();
    }
    printf("%s%s: %d checks, %d failures\n", "kit_assets_test", truncate ? " (truncated files)" : "", checks, failures);
    free(text);
    return failures != 0;
}
