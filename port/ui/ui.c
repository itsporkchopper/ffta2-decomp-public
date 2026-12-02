#include "ui.h"

#include <stdio.h>
#include <stdlib.h>

#include "input.h"
#include "motion.h"
#include "settings.h"

enum { MAX_VIEWS = 16 };
static const View *views[MAX_VIEWS];
static int nviews;
static const View *active;
static SceneState scene;
static Canvas canvas;
static ViewFrame view_frame;
static unsigned long long built[UI_SUB_COUNT], fell_back[UI_SUB_COUNT], passed[UI_SUB_COUNT];
/* continuity: designed <-> not designed switches and the longest run of
 * undesigned frames between designed ones */
static unsigned long long switches, run, longest_run;
static int last_designed = -1;

void ui_register_view(const View *view)
{
    if (nviews < MAX_VIEWS)
        views[nviews++] = view;
}

const View *ui_active_view(void) { return active; }
const SceneState *ui_scene(void) { return &scene; }
Canvas *ui_canvas(void) { return &canvas; }
const ViewFrame *ui_view_frame(void) { return &view_frame; }

static unsigned long long current_frame;
unsigned long long ui_frame(void) { return current_frame; }

/* The settings screen (settings.c) over the paused view. The host opens
 * it from its hotkey and pauses the game (display_sdl.c); a headless run
 * opens it at frame FFTA2_UI_SETTINGS (captures and pointer tests: the
 * game keeps running under it there, and saves only log). */
static Canvas settings_canvas;

static int log_save(void *context, unsigned id, int enabled)
{
    (void)context;
    fprintf(stderr, "settings: save %s %s\n", gameplay_options[id].flag, enabled ? "on" : "off");
    return 0;
}

void ui_settings_refresh(void)
{
    if (settings_is_open())
        settings_build(&settings_canvas, active ? &canvas : NULL);
}

static void settings_frame(unsigned long long frame)
{
    static long long open_at = -2;
    if (open_at == -2) {
        const char *at = getenv("FFTA2_UI_SETTINGS");
        open_at = at ? atoll(at) : -1;
    }
    if (open_at >= 0 && frame == (unsigned long long)open_at) {
        const SettingsStore store = {.save = log_save};
        settings_open(&store);
    }
    if (settings_should_close())
        settings_close();
    ui_settings_refresh();
}

int ui_presenting(void) { return active || settings_is_open(); }
const Canvas *ui_present_canvas(void) { return settings_is_open() ? &settings_canvas : &canvas; }

void ui_vblank(unsigned long long frame)
{
    current_frame = frame;
    motion_frame(frame);
    scene = scene_read();
    ui_input_scene(scene.sub);
    active = NULL;
    for (int i = 0; i < nviews && !active; i++)
        if (views[i]->match(&scene))
            active = views[i];
    int designed = active && !active->passthrough;
    /* FFTA2_UI_TRACE: the sub-state and the view taking it, on change */
    static const View *traced_view;
    static int traced_sub = -1;
    if ((active != traced_view || (int)scene.sub != traced_sub) && getenv("FFTA2_UI_TRACE")) {
        fprintf(stderr, "ui: %s by %s at frame %llu\n", scene_sub_name(scene.sub), active ? active->name : "stock layout",
                frame);
        traced_view = active;
        traced_sub = (int)scene.sub;
    }
    if (last_designed >= 0 && designed != last_designed)
        switches++;
    if (designed) {
        if (run > longest_run)
            longest_run = run;
        run = 0;
    } else if (last_designed >= 0)
        run++;
    last_designed = designed;
    if (!active) {
        fell_back[scene.sub]++;
        settings_frame(frame);
        return;
    }
    if (active->passthrough)
        passed[scene.sub]++;
    else
        built[scene.sub]++;
    view_frame = (ViewFrame){0};
    canvas_clear(&canvas, 0);
    active->build(&scene, &canvas, &view_frame);
    settings_frame(frame);
}

int ui_wide_list_wanted(void)
{
    return active && view_frame.backdrop_3d && scene_map_loaded(&scene);
}

int ui_wide_keeps_hud(void) { return !active || view_frame.keep_ui; }
int ui_wide_keeps_2d(void) { return active && view_frame.keep_2d; }

unsigned long long ui_view_frames(UiSub sub) { return sub < UI_SUB_COUNT ? built[sub] : 0; }
unsigned long long ui_fallback_frames(UiSub sub) { return sub < UI_SUB_COUNT ? fell_back[sub] + passed[sub] : 0; }

void ui_report(void)
{
    unsigned long long views_total = 0, fallback_total = 0, pass_total = 0;
    for (int i = 0; i < UI_SUB_COUNT; i++) {
        views_total += built[i];
        fallback_total += fell_back[i];
        pass_total += passed[i];
        if (built[i] || fell_back[i] || passed[i])
            fprintf(stderr, "ui: %-18s view %llu pass-through %llu fallback %llu\n", scene_sub_name(i), built[i],
                    passed[i], fell_back[i]);
    }
    fprintf(stderr, "ui: frames %llu (view %llu, fallback %llu: pass-through %llu, stock layout %llu)\n",
            views_total + fallback_total + pass_total, views_total, fallback_total + pass_total, pass_total,
            fallback_total);
    fprintf(stderr, "ui: continuity: %llu switches between designed and undesigned, longest undesigned run %llu frames\n",
            switches, run > longest_run ? run : longest_run);
}

int ui_input_event(const UiEvent *event)
{
    if (settings_is_open())
        return settings_input(event);
    return active && active->input && active->input(&scene, event);
}
