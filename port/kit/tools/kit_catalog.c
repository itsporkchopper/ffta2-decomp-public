/* kit_catalog ROM OUT_DIR: write the kit's pictures from the ROM (not its
 * raw palette files, nor tilemaps outside their scenes), the battle map
 * textures, the effect files' pictures (contact sheets per file and kind)
 * and the world map's lookup maps and route graphs drawn, as PNGs under
 * OUT_DIR, with index.tsv (section, id, file, w, h, note)
 * and index.html to browse them. The output is game art: keep it out of
 * git (the build/ tree is ignored). */
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "art.h"
#include "font.h"
#include "kit.h"
#include "kit_assets.h"
#include "kit_display.h"
#include "kit_efx.h"
#include "kit_layout.h"
#include "kit_map.h"
#include "kit_nc.h"
#include "kit_screen.h"
#include "kit_sprite.h"
#include "kit_text.h"
#include "kit_widgets.h"
#include "kit_worldmap.h"

static const char *out_dir;
static FILE *tsv, *html;
static int files, failed;
static char section[64];
static Canvas page;

static void begin(const char *name, const char *what)
{
    char path[1024];
    snprintf(section, sizeof section, "%s", name);
    snprintf(path, sizeof path, "%s/%s", out_dir, name);
    mkdir(path, 0777);
    fprintf(html, "<h2 id=\"%s\">%s</h2><p>%s</p>\n", name, name, what);
}

static void record(const char *id, const char *file, int w, int h, const char *note)
{
    fprintf(tsv, "%s\t%s\t%s\t%d\t%d\t%s\n", section, id, file, w, h, note ? note : "");
    fprintf(html, "<figure><img loading=\"lazy\" src=\"%s\" width=\"%d\" height=\"%d\"><figcaption>%s%s%s</figcaption></figure>\n",
            file, w * (w <= 320 ? 2 : 1), h * (w <= 320 ? 2 : 1), id, note && note[0] ? " &middot; " : "", note ? note : "");
    files++;
}

static void save(const UiImage *img, const char *note, const char *format, ...) __attribute__((format(printf, 3, 4)));
static void save(const UiImage *img, const char *note, const char *format, ...)
{
    char id[128], file[256], path[1280];
    va_list args;
    va_start(args, format);
    vsnprintf(id, sizeof id, format, args);
    va_end(args);
    snprintf(file, sizeof file, "%s/%s.png", section, id);
    snprintf(path, sizeof path, "%s/%s", out_dir, file);
    if (!img || !img->px || img->w <= 0 || img->h <= 0 || kit_write_png(img, path) != 0) {
        failed++;
        return;
    }
    record(id, file, img->w, img->h, note);
}

static void save_page(UiRect r, const char *note, const char *format, ...) __attribute__((format(printf, 3, 4)));
static void save_page(UiRect r, const char *note, const char *format, ...)
{
    char id[128], file[256], path[1280];
    va_list args;
    va_start(args, format);
    vsnprintf(id, sizeof id, format, args);
    va_end(args);
    snprintf(file, sizeof file, "%s/%s.png", section, id);
    snprintf(path, sizeof path, "%s/%s", out_dir, file);
    if (kit_canvas_write_png(&page, r, path) != 0) {
        failed++;
        return;
    }
    record(id, file, r.w, r.h, note);
}

/* A sheet: small images flowed across canvas pages. CROP saves each page
 * cut to what was placed on it (RIGHT, BOTTOM) rather than whole. */
static struct {
    int x, y, row, n, pages, first;
    int crop, right, bottom;
    char name[64];
} sheet;

static void sheet_begin(const char *name)
{
    canvas_clear(&page, UI_RGBA(56, 60, 76, 255));
    sheet.x = 2, sheet.y = 2, sheet.row = 0, sheet.n = 0, sheet.pages = 0, sheet.first = 0;
    sheet.crop = 0, sheet.right = sheet.bottom = 0;
    snprintf(sheet.name, sizeof sheet.name, "%s", name);
}

static void sheet_flush(int last)
{
    if (sheet.n > 0) {
        char note[64];
        snprintf(note, sizeof note, "%d to %d", sheet.first, last);
        UiRect used = sheet.crop ? (UiRect){0, 0, sheet.right + 2, sheet.bottom + 2} : KIT_ALL;
        save_page(used, note, "%s-%02d", sheet.name, sheet.pages++);
    }
    canvas_clear(&page, UI_RGBA(56, 60, 76, 255));
    sheet.x = 2, sheet.y = 2, sheet.row = 0, sheet.n = 0, sheet.right = sheet.bottom = 0;
}

/* Room for a W x H cell; ID is the item's number (for the page's note). */
static UiRect sheet_cell(int w, int h, int id)
{
    if (sheet.x + w > UI_W - 2)
        sheet.x = 2, sheet.y += sheet.row + 2, sheet.row = 0;
    if (sheet.y + h > UI_H - 2) {
        sheet_flush(id - 1);
        sheet.first = id;
    }
    if (sheet.n == 0)
        sheet.first = id;
    UiRect r = {sheet.x, sheet.y, w, h};
    if (r.x + w > sheet.right)
        sheet.right = r.x + w;
    if (r.y + h > sheet.bottom)
        sheet.bottom = r.y + h;
    sheet.x += w + 2;
    if (h > sheet.row)
        sheet.row = h;
    sheet.n++;
    return r;
}

static void textures(void)
{
    begin("textures", "Every UI texture in the ROM, one image per palette bank; rects in index.tsv.");
    for (int t = 0; t < kit_texture_count(); t++) {
        KitTextureInfo info;
        if (kit_texture_info(t, &info) != 0) {
            failed++;
            continue;
        }
        int lang = -1;
        const char *label = kit_texture_label(t, &lang);
        char name[96], note[128];
        if (label && lang >= 0)
            snprintf(name, sizeof name, "%s.%s", label, kit_lang_code(lang));
        else if (label)
            snprintf(name, sizeof name, "%s", label);
        else
            snprintf(name, sizeof name, "unnamed-%d-%d", info.slot, info.sub);
        for (int bank = 0; bank < info.banks; bank++) {
            UiImage img;
            snprintf(note, sizeof note, "bank %d of %d, %d rects, gx %d", bank, info.banks, info.rects, info.gx);
            if (kit_texture_image(t, bank, &img) == 0)
                save(&img, note, "%s.b%d", name, bank);
            else
                failed++;
        }
        for (int i = 0; i < info.rects; i++) {
            UiRect r;
            if (kit_texture_rect(t, i, &r) == 0)
                fprintf(tsv, "texture-rects\t%s#%d\t\t%d\t%d\tx %d y %d\n", name, i, r.w, r.h, r.x, r.y);
        }
    }
}

static void pictures(void)
{
    begin("faces", "Face pictures (art_face, kit_face).");
    for (int i = 1; i <= kit_face_count(); i++) {
        UiImage img;
        if (art_face(i, &img) == 0)
            save(&img, "", "face-%03d", i);
    }
    begin("items", "Item icons (kit_item_icon), 16 x 16, by item id.");
    sheet_begin("items");
    int n = kit_item_icon_count();
    for (int i = 0; i < n; i++) {
        UiRect r = sheet_cell(16, 16, i);
        kit_item_icon(&page, KIT_ALL, r.x, r.y, i, kit_paint());
    }
    sheet_flush(n - 1);
    begin("units", "Menu unit pictures (kit_unit_picture), 32 x 40: each entry's images in a row.");
    sheet_begin("units");
    n = kit_unit_entry_count();
    for (int e = 0; e < n; e++) {
        int images = kit_unit_image_count(e);
        if (images <= 0)
            continue;
        UiRect r = sheet_cell(32 * images, 40, e);
        for (int k = 0; k < images; k++) {
            UiImage img;
            if (art_unit_image(e, k, &img) == 0)
                kit_image(&page, KIT_ALL, r.x + 32 * k, r.y, &img, kit_paint());
        }
    }
    sheet_flush(n - 1);
    begin("icons", "Status icons, named icons, digit sets, inline graphics, button glyphs.");
    canvas_clear(&page, UI_RGBA(56, 60, 76, 255));
    for (int i = 0; i < 22; i++)
        kit_status_icon(&page, KIT_ALL, 4 + 18 * i, 4, i, kit_paint());
    save_page((UiRect){0, 0, 4 + 18 * 22, 24}, "status_icon rects 0-21", "status");
    canvas_clear(&page, UI_RGBA(56, 60, 76, 255));
    int x = 4;
    for (int i = 0; i < KIT_ICON_COUNT; i++) {
        UiImage img;
        UiRect r;
        if (kit_icon_image(i, &img, &r) != 0)
            continue;
        kit_blit(&page, KIT_ALL, (UiRect){x, 4, r.w, r.h}, &img, r, kit_paint());
        x += r.w + 4;
    }
    save_page((UiRect){0, 0, x, 72}, "KIT_ICON_* in order", "named");
    canvas_clear(&page, UI_RGBA(56, 60, 76, 255));
    for (int f = 0; f < KIT_DIGITS_COUNT; f++) {
        KitNumber num = {10, 1, KIT_LEFT, 1, 0, {0}};
        kit_number(&page, KIT_ALL, 4, 4 + 16 * f, (KitDigits)f, 123456789, &num);
    }
    save_page((UiRect){0, 0, 140, 8 + 16 * KIT_DIGITS_COUNT}, "KIT_DIGITS_* in order", "digits");
    canvas_clear(&page, UI_RGBA(56, 60, 76, 255));
    int icons[2] = {1, 2};
    for (int i = 0; i < KIT_INLINE_GRAPHICS; i++)
        kit_inline_graphic(&page, KIT_ALL, 4 + 22 * i, 4, i, 0, icons);
    save_page((UiRect){0, 0, 4 + 22 * KIT_INLINE_GRAPHICS, 24}, "inline graphics 0-27", "inline");
    canvas_clear(&page, UI_RGBA(56, 60, 76, 255));
    for (int device = 0, row = 0; device < 2; device++)
        for (int pad = 0; pad < (device ? UI_PAD_COUNT : 1); pad++, row++) {
            x = 4;
            for (int g = 0; g < UI_GLYPH_COUNT; g++)
                x += 4 + kit_button(&page, KIT_ALL, x, 4 + 20 * row, (UiGlyph)g, (UiDevice)device, (UiPadLayout)pad);
        }
    save_page((UiRect){0, 0, 420, 8 + 20 * 5}, "keyboard, then DS, Nintendo, Xbox, PlayStation pads", "buttons");
}

static void fonts(void)
{
    begin("font", "Every glyph in every font palette block (kit_text_style's ink), and the UI colour table.");
    for (int ink = 0; ink < font_palette_count(); ink++) {
        canvas_clear(&page, UI_RGBA(96, 96, 104, 255));
        for (int g = 1; g < 0xc0; g++) {
            UiImage img;
            if (kit_glyph_image((unsigned int)g, ink, &img) == 0)
                kit_image(&page, KIT_ALL, 4 + 19 * ((g - 1) % 32), 4 + 18 * ((g - 1) / 32), &img, kit_paint());
        }
        save_page((UiRect){0, 0, 616, 116}, "glyphs 1-191", "ink-%02d", ink);
    }
    canvas_clear(&page, 0);
    for (int i = 0; i < kit_color_count(); i++)
        kit_fill(&page, KIT_ALL, (UiRect){2 + 20 * (i % 16), 2 + 20 * (i / 16), 18, 18}, kit_color(i));
    save_page((UiRect){0, 0, 324, 4 + 20 * ((kit_color_count() + 15) / 16)}, "menu_color.bin, index order", "menu-colors");
}

static void windows(void)
{
    static const char *const names[KIT_FRAME_COUNT] = {"framed", "full", "list", "plain", "mirror"};
    begin("windows", "Window frames by style and palette bank, the message frame, titles, scrollbar, marks.");
    for (int style = 0; style < KIT_FRAME_COUNT; style++)
        for (int bank = 0; bank < 3; bank++) {
            canvas_clear(&page, 0);
            KitFrame f = kit_frame_default();
            f.palette = bank;
            kit_frame(&page, KIT_ALL, (UiRect){0, 0, 128, 80}, (KitFrameStyle)style, &f);
            save_page((UiRect){0, 0, 128, 80}, "128 x 80", "frame-%s.b%d", names[style], bank);
        }
    for (int right = 0; right < 2; right++) {
        canvas_clear(&page, 0);
        kit_message_frame(&page, KIT_ALL, 0, 0, 240, right, NULL);
        kit_more_marker_draw(&page, KIT_ALL, 0, 0, 240, 0, right, 0);
        save_page((UiRect){0, 0, 240, 72}, right ? "placements 1 and 3" : "placements 0 and 2", "message-%d", right);
    }
    canvas_clear(&page, UI_RGBA(56, 60, 76, 255));
    for (int sel = 2; sel < 2 + kit_window_title_count(); sel++)
        kit_window_title(&page, KIT_ALL, (UiRect){90 * ((sel - 2) % 6), 16 * ((sel - 2) / 6), 90, 16}, sel, KIT_FRAME_FRAMED, -1);
    save_page((UiRect){0, 0, 546, 36}, "window title selectors 2-13", "titles");
    canvas_clear(&page, UI_RGBA(56, 60, 76, 255));
    kit_scrollbar(&page, KIT_ALL, 8, 4, 100, 4, 16, 5, 0x2c, 0x2d);
    kit_scrollbar(&page, KIT_ALL, 28, 4, 100, 4, 16, 5, 0x2e, 0x2f);
    kit_choice_indicator(&page, KIT_ALL, 60, 4, 0, 0, -1);
    kit_choice_indicator(&page, KIT_ALL, 76, 4, 1, 0, -1);
    kit_choice_indicator(&page, KIT_ALL, 92, 4, 0, 1, -1);
    kit_sword_cursor(&page, KIT_ALL, 70, 60, 0);
    kit_scroll_arrow(&page, KIT_ALL, 90, 40, 0);
    kit_page_arrow(&page, KIT_ALL, 60, 70, 0);
    save_page((UiRect){0, 0, 110, 108}, "scrollbars, choice indicators, cursor, arrows", "marks");
}

static int cell_text(void *user, KitLayout *cell, int item)
{
    (void)user;
    for (int i = 0; i < kit_layout_count(cell); i++)
        if (kit_layout_at(cell, i)->e.kind == DSL_TEXT)
            kit_layout_format(cell, kit_layout_at(cell, i)->e.id, "Item %d", item + 1);
    return 1;
}

static void layouts(void)
{
    begin("layouts", "Every UI layout as its file has it (texts and lists filled with placeholders), "
                     "a DS screen outlined at the canvas's centre. Element tables in index.tsv.");
    UiRect ds = kit_ds_screen(KIT_AT_CENTERED, 0, 0);
    for (int language = 0; language < KIT_LANGUAGES; language++) {
        kit_set_language(language);
        for (int f = 0; f < kit_layout_file_count(); f++) {
            const char *name = kit_layout_file(f);
            for (int index = 0; index < kit_layout_ids(name); index++) {
                int id = kit_layout_id(name, index);
                KitLayout *l = NULL;
                if (kit_layout_open(name, id, &l) != 0) {
                    failed++;
                    continue;
                }
                for (int i = 0; i < kit_layout_count(l); i++) {
                    KitElement *k = kit_layout_at(l, i);
                    if (k->e.kind == DSL_TEXT)
                        kit_layout_format(l, k->e.id, "T%d", k->e.id);
                    if (k->e.kind == DSL_LIST)
                        kit_layout_list(l, k->e.id, 12, cell_text, NULL), kit_layout_select(l, k->e.id, 0);
                    if (language == 0)
                        fprintf(tsv, "layout-elements\t%s.%d#%d\t\t%d\t%d\tid %d kind %d parent %d x %d y %d\n", name, id, i,
                                k->e.w, k->e.h, k->e.id, k->e.kind, k->e.parent, k->e.x, k->e.y);
                }
                canvas_clear(&page, UI_RGBA(40, 44, 60, 255));
                kit_outline(&page, KIT_ALL, kit_inset(ds, -1), 1, UI_RGBA(255, 255, 255, 48));
                failed += kit_layout_draw(&page, KIT_ALL, ds.x, ds.y, l, NULL) != 0;
                char note[96];
                const DslLayout *info = kit_layout_info(l);
                snprintf(note, sizeof note, "%d elements, origin %d,%d size %dx%d", info->count, info->origin_x,
                         info->origin_y, info->width, info->height);
                static const char *const codes[KIT_LANGUAGES] = {"us", "de", "es", "fr"};
                save_page(KIT_ALL, note, "%s.%d.%s", name, id, codes[language]);
                kit_layout_free(l);
            }
        }
    }
    kit_set_language(KIT_US);
}

static void subscreen(void)
{
    begin("nc", "Sub-screen resources (nc.pak): scenes whole (the DS shows the top 256 x 192), sprite lists, job labels.");
    static const char *const codes[4] = {"us", "de", "es", "fr"};
    for (int language = 0; language < 4; language++) {
        kit_nc_set_language(language);
        for (int i = 0; i < kit_nc_scene_count(); i++) {
            UiImage img;
            const char *name = "";
            if (kit_nc_scene(i, &img, &name) == 0)
                save(&img, name, "scene-%02d.%s", i, codes[language]);
            else
                failed++;
        }
        for (int entry = 0; entry < 0x58; entry++) {
            int lists = kit_nc_sprite_lists(entry), palette = 0, bpp = 0;
            if (lists <= 0 || kit_nc_sprite_format(entry, &bpp, &palette) != 0)
                continue;
            char name[64];
            snprintf(name, sizeof name, "sprites-%02x.%s", entry, codes[language]);
            sheet_begin(name);
            for (int list = 0; list < lists; list++) {
                UiImage img;
                int ox, oy;
                if (kit_nc_sprite(entry, list, palette, &img, &ox, &oy) != 0 || img.w <= 0)
                    continue;
                UiRect r = sheet_cell(img.w > 600 ? 600 : img.w, img.h > 340 ? 340 : img.h, list);
                kit_image(&page, r, r.x, r.y, &img, kit_paint());
            }
            sheet_flush(lists - 1);
        }
    }
    kit_nc_set_language(0);
    sheet_begin("job-labels");
    for (int job = 0; job < 256; job++) {
        UiImage img;
        if (kit_nc_job_label(job, &img) != 0)
            continue;
        UiRect r = sheet_cell(img.w, img.h, job);
        kit_image(&page, KIT_ALL, r.x, r.y, &img, kit_paint());
    }
    sheet_flush(255);
}

static void files_by_path(void)
{
    begin("world", "World map art: area pictures (all hidden nodes revealed), node graphics, .tex files, cels.");
    for (int area = 1; area < KIT_WORLDMAP_AREAS; area++) {
        UiImage img;
        if (kit_worldmap_area(area, 0xffffffffu, &img) == 0)
            save(&img, "all patches applied", "area-%02d", area);
    }
    sheet_begin("node-gra");
    for (int node = 0; node < kit_node_gra_count(); node++) {
        UiImage img;
        if (kit_node_gra(node, &img) != 0)
            continue;
        UiRect r = sheet_cell(img.w, img.h, node);
        kit_image(&page, KIT_ALL, r.x, r.y, &img, kit_paint());
    }
    sheet_flush(kit_node_gra_count() - 1);
    for (int i = 0; i < kit_memtex_path_count(); i++) {
        UiImage img;
        const char *path = kit_memtex_path(i);
        if (kit_memtex(path, &img) == 0)
            save(&img, path, "tex-%02d", i);
        else
            failed++;
    }
    for (int i = 0; i < kit_cel_path_count(); i++) {
        const char *path = kit_cel_path(i);
        char name[64];
        snprintf(name, sizeof name, "cels-%02d", i);
        sheet_begin(name);
        int n = kit_cel_count(path);
        for (int k = 0; k < n; k++) {
            UiImage img;
            KitCel cel;
            if (kit_cel(path, k, NULL, &cel, &img) != 0 || img.w <= 0)
                continue;
            UiRect r = sheet_cell(img.w > 600 ? 600 : img.w, img.h > 340 ? 340 : img.h, k);
            kit_image(&page, r, r.x, r.y, &img, kit_paint());
        }
        sheet_flush(n - 1);
        fprintf(tsv, "cel-files\t%s\t\t0\t0\t%s, %d frames\n", name, path, n);
    }
}

static void sprites(void)
{
    begin("sprites", "Unit sprite sets (kit_sprite): each set's frames at palette 0.");
    for (int set = 0; set < kit_sprite_set_count(); set++) {
        int frames = kit_sprite_frame_count(set);
        if (frames <= 0)
            continue;
        char name[64];
        snprintf(name, sizeof name, "set-%03d", set);
        sheet_begin(name);
        for (int f = 0; f < frames; f++) {
            UiImage img;
            int ax, ay;
            if (kit_sprite_frame_image(set, f, 0, &img, &ax, &ay) != 0 || img.w <= 0)
                continue;
            UiRect r = sheet_cell(img.w > 600 ? 600 : img.w, img.h > 340 ? 340 : img.h, f);
            kit_image(&page, r, r.x, r.y, &img, kit_paint());
        }
        sheet_flush(frames - 1);
        fprintf(tsv, "sprite-sets\t%s\t\t0\t0\t%d frames, %d animations, %d palettes\n", name, frames,
                kit_sprite_animation_count(set), kit_sprite_palette_count(set));
    }
}

static void maps(void)
{
    begin("maps", "Battle map textures (kit_map_texture): every record's TEX descriptors in every palette variant, "
                  "each with its own PLTT descriptor, WIDTH x the rows the upload fills.");
    int n = kit_map_count();
    if (n <= 0)
        failed++;
    for (int rec = 0; rec < n; rec++) {
        KitMapRecord r;
        if (kit_map_record(rec, &r) != 0) {
            failed++;
            continue;
        }
        for (int tex = 0; tex < r.textures; tex++) {
            KitMapTexture t;
            if (kit_map_texture_info(rec, tex, &t) != 0) {
                failed++;
                continue;
            }
            for (int v = 0; v < r.variants; v++) {
                KitBitmap b;
                char note[128];
                snprintf(note, sizeof note, "map id %d, %d x %d (%d rows), format %d, PLTT %d, variant %d of %d", r.map_id,
                         t.width, t.height, t.rows, t.format, t.palette, v, r.variants);
                if (kit_map_texture(rec, tex, v, &b) != 0) {
                    failed++;
                    continue;
                }
                save(&b.img, note, "map-%03d-t%02d-v%d", rec, tex, v);
                kit_bitmap_free(&b);
            }
        }
    }
}

/* One effect picture on the current sheet, or saved alone when it is
 * larger than a page; ID numbers it on the sheet. */
static void efx_put(KitBitmap *b, int id, const char *alone, int file, int k)
{
    if (b->img.w > UI_W - 4 || b->img.h > UI_H - 4) {
        save(&b->img, "larger than a sheet page", "efx-%03d-%s-%02d", file, alone, k);
    } else {
        UiRect r = sheet_cell(b->img.w, b->img.h, id);
        kit_image(&page, r, r.x, r.y, &b->img, kit_paint());
    }
    kit_bitmap_free(b);
}

/* A sheet of file FILE's pictures of WHAT, its pages cut to what they hold. */
static void efx_sheet(int file, const char *what)
{
    char name[64];
    snprintf(name, sizeof name, "efx-%03d-%s", file, what);
    sheet_begin(name);
    sheet.crop = 1;
}

static void effects(void)
{
    begin("effects", "Effect file pictures (kit_efx.h), contact sheets per file and kind, in payload order: textures, "
                     "sprite logical frames (each frame's first record, kit_efx_sprite_image), OAM sprite frames (with "
                     "the colour transfer their element pairs), BG3 screens. Names and counts in index.tsv.");
    int n = kit_efx_count();
    if (n <= 0)
        failed++;
    for (int file = 0; file < n; file++) {
        KitEfxInfo info;
        if (kit_efx_info(file, &info) != 0) {
            failed++;
            continue;
        }
        int frames = 0, oam_frames = 0;
        KitBitmap b;
        if (info.textures > 0) {
            efx_sheet(file, "textures");
            for (int i = 0; i < info.textures; i++)
                if (kit_efx_texture_image(file, i, &b) == 0)
                    efx_put(&b, i, "texture", file, i);
                else
                    failed++;
            sheet_flush(info.textures - 1);
        }
        if (info.sprites > 0) {
            efx_sheet(file, "frames");
            for (int i = 0; i < info.sprites; i++) {
                KitEfxSprite sp;
                if (kit_efx_sprite(file, i, &sp) != 0) {
                    failed++;
                    continue;
                }
                for (int f = 0; f < sp.logical_frames; f++, frames++) {
                    int first;
                    if (kit_efx_sprite_frame(file, i, f, &first, NULL) >= 0 && kit_efx_sprite_image(file, i, first, &b) == 0)
                        efx_put(&b, frames, "frame", file, frames);
                    else
                        failed++;
                }
            }
            sheet_flush(frames - 1);
        }
        if (info.oams > 0) {
            efx_sheet(file, "oam");
            for (int i = 0; i < info.oams; i++) {
                KitEfxOam o;
                if (kit_efx_oam(file, i, &o) != 0) {
                    failed++;
                    continue;
                }
                for (int f = 0; f < o.frames; f++, oam_frames++)
                    if (kit_efx_oam_image(file, i, f, -1, &b, NULL, NULL) == 0)
                        efx_put(&b, oam_frames, "oam", file, oam_frames);
                    else
                        failed++;
            }
            sheet_flush(oam_frames - 1);
        }
        if (info.bg3s > 0) {
            efx_sheet(file, "bg3");
            for (int i = 0; i < info.bg3s; i++)
                if (kit_efx_bg3_image(file, i, &b) == 0)
                    efx_put(&b, i, "bg3", file, i);
                else
                    failed++;
            sheet_flush(info.bg3s - 1);
        }
        const char *path = kit_efx_name_count(file) > 0 ? kit_efx_name(file, 0) : NULL;
        fprintf(tsv, "efx-files\tefx-%03d\t\t0\t0\tpc.idx %d.%d, first candidate name %s (kit_efx_name); %d textures, "
                     "%d sprites (%d frames), %d OAM sprites (%d frames), %d BG3 screens\n",
                file, info.slot, info.sub, path ? path : "(none)", info.textures, info.sprites, frames, info.oams,
                oam_frames, info.bg3s);
    }
}

/* ---------------------------------------------------- world map data */

static unsigned int area_colour(int id)
{
    if (id <= 0)
        return UI_RGBA(30, 30, 36, 255);
    unsigned int h = (unsigned int)id * 2654435761u;
    return UI_RGBA(60 + (h >> 8 & 127), 60 + (h >> 16 & 127), 60 + (h >> 24 & 127), 255);
}

/* Lookup WHICH in false colour at SCALE with its top-left at X0, Y0. */
static void draw_lookup(int which, int x0, int y0, int scale)
{
    KitWorldLookup l;
    if (kit_worldmap_lookup(which, &l) != 0) {
        failed++;
        return;
    }
    for (int y = 0; y < 2 * l.height; y++)
        for (int x = 0; x < 2 * l.width; x++)
            kit_fill(&page, KIT_ALL, (UiRect){x0 + x * scale, y0 + y * scale, scale, scale},
                     area_colour(kit_worldmap_area_at(which, x, y)));
}

static int scaled(float v, int scale)
{
    return (int)floorf(v * (float)scale + 0.5f);
}

/* Graph G at SCALE from X0, Y0: each edge along its spline (the game's
 * marker path, kit_worldmap_graph_route) in ROUTE, its route points as
 * dots, the nodes in NODE with their numbers. */
static void draw_graph(int g, int x0, int y0, int scale, unsigned int route, unsigned int node)
{
    KitWorldGraph gr;
    if (kit_worldmap_graph(g, &gr) != 0) {
        failed++;
        return;
    }
    for (int i = 0; i < gr.edges; i++) {
        KitWorldEdge e;
        if (kit_worldmap_graph_edge(g, i, &e) != 0) {
            failed++;
            continue;
        }
        int steps = (e.last - e.first) * 16, px = 0, py = 0;
        for (int k = 0; k <= steps; k++) {
            float x, y;
            if (kit_worldmap_graph_route(g, i, 0, (float)k / 16.0f, &x, &y) != 0)
                break;
            int qx = x0 + scaled(x, scale), qy = y0 + scaled(y, scale);
            if (k > 0)
                kit_line(&page, KIT_ALL, px, py, qx, qy, route);
            px = qx, py = qy;
        }
        for (int p = e.first; p <= e.last; p++) {
            KitWorldPoint pt;
            if (kit_worldmap_graph_point(g, p, &pt) == 0)
                kit_fill(&page, KIT_ALL, (UiRect){x0 + pt.x * scale - 1, y0 + pt.y * scale - 1, 2, 2}, route);
        }
    }
    KitTextStyle st = kit_text_style(KIT_INK_DEFAULT, KIT_LEFT);
    st.shadow = 1;
    for (int i = 0; i < gr.nodes; i++) {
        KitWorldPoint p;
        if (kit_worldmap_graph_node(g, i, &p) != 0) {
            failed++;
            continue;
        }
        int x = x0 + p.x * scale, y = y0 + p.y * scale;
        kit_fill(&page, KIT_ALL, (UiRect){x - 2, y - 2, 5, 5}, node);
        kit_text_format(&page, KIT_ALL, (UiRect){x + 4, y - 16, 32, 16}, &st, "%d", i);
    }
}

static void worldmap_data(void)
{
    begin("worlddata", "World map data (kit_worldmap.h), drawn: the area lookup maps in false colour (one colour "
                       "per area id, id 0 darkest), World.bin's routes along their splines (white) and nodes (red, "
                       "numbered), the ship line (cyan), and each area file's graph at 3x.");
    KitTextStyle st = kit_text_style(KIT_INK_DEFAULT, KIT_LEFT);
    canvas_clear(&page, UI_RGBA(16, 16, 20, 255));
    draw_lookup(KIT_WORLDMAP_LOOKUP_WORLD, 0, 0, 1);
    draw_graph(KIT_WORLDMAP_GRAPH_WORLD, 0, 0, 1, UI_RGBA(255, 255, 255, 255), UI_RGBA(255, 40, 40, 255));
    draw_graph(KIT_WORLDMAP_GRAPH_SHIP, 0, 0, 1, UI_RGBA(0, 230, 255, 255), UI_RGBA(0, 120, 255, 255));
    kit_text_markup(&page, KIT_ALL, (UiRect){4, 300, 632, 16}, "world_mini.bin; World.bin and ship_line.bin over it", &st);
    save_page(KIT_ALL, "world map pixels, 1:1", "world");
    canvas_clear(&page, UI_RGBA(16, 16, 20, 255));
    draw_lookup(KIT_WORLDMAP_LOOKUP_MINI, 0, 0, 2);
    kit_text_markup(&page, KIT_ALL, (UiRect){4, 300, 632, 16}, "mini_world_mini.bin at 2x", &st);
    save_page(KIT_ALL, "territory mini map pixels, 2x", "mini");
    for (int a = 1; a < KIT_WORLDMAP_AREA_FILES; a++) {
        canvas_clear(&page, UI_RGBA(40, 44, 52, 255));
        draw_graph(a, 0, 0, 3, UI_RGBA(250, 220, 120, 255), UI_RGBA(255, 60, 60, 255));
        const char *path = kit_worldmap_graph_path(a);
        kit_text_markup(&page, KIT_ALL, (UiRect){4, 340, 632, 16}, path ? path : "", &st);
        save_page(KIT_ALL, path, "area-%02d", a);
    }
}

static void displays(void)
{
    begin("displays", "Display instances (.ebn/.obn banners and indicators) at four moments of their animation.");
    for (int i = 0; i < kit_display_count(); i++) {
        const KitDisplayInfo *info = kit_display_info(i);
        KitDisplay d;
        if (!info || kit_display_open(i, "us", &d) != 0) {
            failed++;
            continue;
        }
        int ticks = info->ticks > 0 ? info->ticks : 1;
        for (int k = 0; k < 4; k++) {
            canvas_clear(&page, UI_RGBA(40, 44, 60, 255));
            kit_display_draw(&page, KIT_ALL, UI_W / 2, UI_H / 2, &d, ticks * k / 4, NULL);
            char note[128];
            snprintf(note, sizeof note, "%s, tick %d of %d", info->what ? info->what : "", ticks * k / 4, ticks);
            save_page(KIT_ALL, note, "display-%02d-%d", i, k);
        }
    }
}

int main(int argc, char **argv)
{
    if (argc < 3) {
        fprintf(stderr, "usage: kit_catalog ROM OUT_DIR\n");
        return 2;
    }
    if (kit_open(argv[1]) != 0) {
        fprintf(stderr, "kit_catalog: cannot open %s\n", argv[1]);
        return 1;
    }
    out_dir = argv[2];
    mkdir(out_dir, 0777);
    char path[1024];
    snprintf(path, sizeof path, "%s/index.tsv", out_dir);
    tsv = fopen(path, "w");
    snprintf(path, sizeof path, "%s/index.html", out_dir);
    html = fopen(path, "w");
    if (!tsv || !html) {
        fprintf(stderr, "kit_catalog: cannot write under %s\n", out_dir);
        return 1;
    }
    fprintf(tsv, "section\tid\tfile\tw\th\tnote\n");
    fprintf(html, "<!doctype html><meta charset=\"utf-8\"><title>UI kit catalog</title>\n"
                  "<style>body{background:#22242c;color:#ddd;font:13px system-ui;margin:16px}"
                  "img{image-rendering:pixelated;background:#444a5c;display:block}"
                  "figure{display:inline-block;margin:4px;vertical-align:top}"
                  "figcaption{max-width:320px;color:#aab;font-size:11px}a{color:#9cf}</style>\n"
                  "<h1>UI kit catalog</h1><p>"
                  "<a href=\"#textures\">textures</a> <a href=\"#faces\">faces</a> <a href=\"#items\">items</a> "
                  "<a href=\"#units\">units</a> <a href=\"#icons\">icons</a> <a href=\"#font\">font</a> "
                  "<a href=\"#windows\">windows</a> <a href=\"#layouts\">layouts</a> <a href=\"#nc\">nc</a> "
                  "<a href=\"#world\">world</a> <a href=\"#sprites\">sprites</a> <a href=\"#displays\">displays</a> "
                  "<a href=\"#maps\">maps</a> <a href=\"#effects\">effects</a> <a href=\"#worlddata\">worlddata</a></p>\n");
    textures();
    pictures();
    fonts();
    windows();
    layouts();
    subscreen();
    files_by_path();
    sprites();
    displays();
    maps();
    effects();
    worldmap_data();
    fclose(tsv);
    fclose(html);
    printf("kit_catalog: %d images under %s, %d failures\n", files, out_dir, failed);
    return failed ? 1 : 0;
}
