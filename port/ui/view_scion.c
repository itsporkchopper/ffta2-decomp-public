/* The Scion summons' dual-screen effect, designed for one screen
 * (docs/native/views/remaining.md section 4; DSR =
 * src/main/DualScreen3DRuntime.c), phase by phase (port/ui/read_story.h):
 *
 *   fading     the battle stays as the battle view shows it, widened and
 *              full-bleed, while the DS fits the map in view and fades
 *              both screens to black (DSR:182-230, :226-228): the widened
 *              3D shows the fade (seen in present shots; where the
 *              presentation applies it was not traced), the battle view's
 *              panels fade with it;
 *   black,     one 256x384 picture across both screens (each swap renders
 *   running    one half and shows the other as a capture): the upper
 *              screen above the lower, 1:1 and centred, 12 rows cut at the
 *              top and the bottom so the 384 rows fit 360, the canvas
 *              around it filled from the picture's own edges. No UI is
 *              drawn (DSR:233 pauses the game's UI task); no input is read;
 *   restoring  the screens white from DSR:266 while the battle is rebuilt:
 *              the whole canvas white as the DS shows it; from the fade-in
 *              (:323) the battle as in "fading", faded in from white, until
 *              the effect's status leaves 3 (:326). */
#include "gpu2d.h"
#include "io.h"
#include "read_story.h"
#include "shell_kit.h"
#include "ui.h"
#include "view.h"
#include "widgets.h"

enum { PIC_W = COMPOSE_WIDTH, CUT = (2 * COMPOSE_HEIGHT - UI_H) / 2, PIC_X = (UI_W - PIC_W) / 2 };

extern const View view_battle;

static ScionPhase phase;
static SceneState battle_scene;
static int battle_drawn;

static int match(const SceneState *scene)
{
    if (!ui_kit_ready() || scene->scene != 2)
        return 0;
    phase = scion_phase();
    battle_drawn = 0;
    switch (phase) {
    case SCION_NONE:
        return 0;
    case SCION_FADING:
    case SCION_RESTORING:
        battle_scene = *scene;
        battle_scene.sub = UI_SUB_BATTLE;
        battle_scene.family = UI_FAMILY_BATTLE;
        battle_drawn = view_battle.match(&battle_scene);
        return 1;
    default:
        return 1;
    }
}

static unsigned int rgb6_rgba(unsigned int c)
{
    unsigned int r = c & 63, g = (c >> 6) & 63, b = (c >> 12) & 63;
    return UI_RGBA(r << 2 | r >> 4, g << 2 | g >> 4, b << 2 | b >> 4, 255);
}

/* ENGINE's picture rows FIRST..FIRST+ROWS-1 as the DS shows them, whatever
 * each line displays (layers, a VRAM capture), at X, Y; black while the
 * engine is powered off (as gpu2d_screens_rgb). */
static void draw_screen(Canvas *c, int engine, int first, int rows, int x, int y)
{
    const ComposeFrame *f = &gpu2d_compose_frame;
    unsigned int power = IO16(0x304);
    if (!(power & 1) || !(power & (engine ? 0x200 : 0x2))) {
        canvas_fill(c, (UiRect){x, y, PIC_W, rows}, UI_RGBA(0, 0, 0, 255));
        return;
    }
    for (int sy = first; sy < first + rows; sy++) {
        ComposeLine line = f->scanlines[engine][sy];
        unsigned int *out = c->px[y + sy - first] + x;
        for (int sx = 0; sx < PIC_W; sx++)
            out[sx] = rgb6_rgba(compose_display(line, f->pixels[engine][sy][sx]));
    }
}

static void build(const SceneState *scene, Canvas *c, ViewFrame *frame)
{
    unsigned int flat;
    if (phase == SCION_RESTORING && shell_screen_flat(1 - scene->top_engine, &flat)) {
        /* white (or black) while the battle is rebuilt, as the DS */
        shell_transition(c, frame, 1 - scene->top_engine);
        return;
    }
    if (phase == SCION_FADING || phase == SCION_RESTORING) {
        /* the widened battlefield, shown faded as the DS fades engine A (Graphics_FadeToBlack(3, ...), DSR:228;
         * Graphics_RequestWhiteModeFadeIn(3, ...), :323) */
        if (battle_drawn)
            view_battle.build(&battle_scene, c, frame);
        frame->backdrop_3d = 1;
        frame->backdrop = UI_RGBA(0, 0, 0, 255);
        shell_brightness_art(c, (UiRect){0, 0, UI_W, UI_H}, 0, COMPOSE_HEIGHT / 2);
        return;
    }
    frame->backdrop = UI_RGBA(0, 0, 0, 255);
    int upper = scene->top_engine;
    draw_screen(c, upper, CUT, COMPOSE_HEIGHT - CUT, PIC_X, 0);
    draw_screen(c, 1 - upper, 0, COMPOSE_HEIGHT - CUT, PIC_X, COMPOSE_HEIGHT - CUT);
    shell_extend_around(c, (UiRect){PIC_X, 0, PIC_W, UI_H});
}

static int input(const SceneState *scene, const UiEvent *e)
{
    /* the effect reads no input; whether the battle reads any while it
     * fades out is not established, so clicks are not turned into keys */
    (void)scene;
    (void)e;
    return 0;
}

const View view_scion = {"scion", match, build, input};
