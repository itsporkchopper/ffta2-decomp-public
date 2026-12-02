/* The credits, designed for one screen (docs/native/views/shell.md,
 * Credits): the staff roll's back plate (`sroll_back` rect 0) and the
 * current page (`sroll_%03d`, faded in and out at the window's ramp)
 * centred, the plate's edges extended to the canvas sides; the DS's screen
 * fades applied. No input: the staff roll reads none. */
#include <string.h>

#include "art.h"
#include "ram.h"
#include "read_shell.h"
#include "shell_kit.h"
#include "ui.h"
#include "view.h"
#include "widgets.h"

static CreditsSnapshot snap;

static int match(const SceneState *scene)
{
    if (scene->sub != UI_SUB_CREDITS || !ui_kit_ready())
        return 0;
    shell_trace_roots("credits");
    if (!credits_read(&snap) || shell_foreign_windows() || shell_text_windows())
        return 0;
    static const uint32_t roots[] = {0x02133164}; /* StaffRoll_WindowProc */
    return ui_roots_only(roots, 1, 0x02133164);
}

static void build(const SceneState *scene, Canvas *c, ViewFrame *frame)
{
    (void)scene;
    frame->backdrop = UI_RGBA(0, 0, 0, 255);
    /* the window is 256 x 192 at the screen's origin (StaffRollWindowRuntime.c:155) */
    UiRect plate = {(UI_W - 256) / 2, (UI_H - 192) / 2, 256, 192};
    canvas_fill(c, (UiRect){0, 0, UI_W, UI_H}, UI_RGBA(0, 0, 0, 255));
    UiImage back, page;
    UiRect r;
    if (snap.back[0] && art_ui_texture(snap.back, &back) == 0 && art_ui_texture_rect(snap.back, 0, &r) == 0)
        canvas_blit(c, plate, plate.x, plate.y, &back, r);
    /* the plate's edges carried to the canvas, above and below as well */
    UiRect column = {plate.x, 0, plate.w, UI_H};
    for (int y = 0; y < plate.y; y++)
        memcpy(c->px[y] + plate.x, c->px[plate.y] + plate.x, (size_t)plate.w * 4);
    for (int y = plate.y + plate.h; y < UI_H; y++)
        memcpy(c->px[y] + plate.x, c->px[plate.y + plate.h - 1] + plate.x, (size_t)plate.w * 4);
    shell_extend_sides(c, column);
    if (snap.alpha > 0 && art_ui_texture(snap.page_name, &page) == 0) {
        Canvas *layer = shell_layer();
        canvas_blit(layer, plate, plate.x, plate.y, &page, (UiRect){0, 0, page.w, page.h});
        shell_layer_composite(c, plate, snap.alpha);
    }
    shell_brightness(c, (UiRect){0, 0, UI_W, UI_H}, 0, 96);
}

static int input(const SceneState *scene, const UiEvent *e)
{
    (void)scene;
    (void)e;
    return 0;
}

const View view_credits = {"credits", match, build, input};
