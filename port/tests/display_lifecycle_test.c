/* Exercise the SDL and Metal lifecycle without loading a ROM. */
#include <SDL3/SDL.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "display_sdl.h"
#include "gameplay_overlay.h"
#include "gpu3d.h"

#include "../host/display_sdl.c"

static int recording_raster;
static int alerts;
static bool expect_window;
static unsigned int fixture_keys, fixture_touches, fixture_audio_events, fixture_overlays;

ComposeFrame gpu2d_compose_frame;
unsigned char io_regs[IO_SIZE];

ScreenLayout screen_layout_current(int use_one_screen)
{
    assert(!use_one_screen);
    return screen_layout_make(LAYOUT_STACKED, 0);
}

int battle_wide_active(void) { return 0; }
int gpu2d_top_engine(void) { return 0; }
const RasterInput *gpu3d_raster_input(void) { return NULL; }
const RasterInput *gpu3d_wide_input(void) { return NULL; }
const RasterInput *gpu3d_raster_input_scaled(unsigned int scale) { (void)scale; return NULL; }
void io_set_keys(unsigned int keys) { fixture_keys = keys; }
void arm7_set_xy(unsigned int xy) { (void)xy; }
void arm7_set_touch(int touched, int x, int y)
{
    if (touched) {
        assert(x == 30 && y == 48);
        fixture_touches++;
    }
}

int gameplay_overlay_open(SDL_Window *parent, AppSettings *settings, GameplayOverrides cli)
{
    (void)settings;
    (void)cli;
    assert(parent == window);
    fixture_overlays++;
    return 0;
}

int gameplay_overlay_should_close(void) { return 0; }
void audio_set_fast_forward(int enabled) { (void)enabled; }
void audio_device_removed(SDL_AudioDeviceID device)
{
    assert(device == 123);
    fixture_audio_events++;
}

bool SDLCALL SDL_ShowSimpleMessageBox(SDL_MessageBoxFlags flags, const char *title,
                                     const char *body, SDL_Window *window)
{
    assert(flags == SDL_MESSAGEBOX_ERROR && (window != NULL) == expect_window);
    assert(!strcmp(title, "Display unavailable"));
    const char *detail = strstr(body, "\n\n");
    assert(detail && detail[2]);
    if (window)
        assert(SDL_GetWindowID(window) != 0);
    else
        assert(strstr(detail, "missing-test-driver"));
    alerts++;
    return true;
}

void gameplay_overlay_close(void) {}
void gpu3d_record_raster(int enabled) { recording_raster = enabled; }
void gpu3d_set_wide_scale(unsigned int scale) { (void)scale; }
/* the one-screen kit (agent/onescreen): no view is up here, so the window
 * keeps the stock layout and these never take effect */
const View *ui_active_view(void) { return NULL; }
UiFit ui_fit(int window_w, int window_h) { (void)window_w, (void)window_h; return (UiFit){0}; }
int ui_input_event(const UiEvent *event) { (void)event; return 0; }
UiInjection ui_input_take(unsigned int scene) { (void)scene; return (UiInjection){0}; }
int ui_kit_ready(void) { return 0; }
const Canvas *ui_present_canvas(void) { return NULL; }
int ui_presenting(void) { return 0; }
static const SceneState no_scene;
const SceneState *ui_scene(void) { return &no_scene; }
void ui_set_device(UiDevice device) { (void)device; }
void ui_set_pad_layout(UiPadLayout pad) { (void)pad; }
void ui_settings_refresh(void) {}
static const ViewFrame no_frame;
const ViewFrame *ui_view_frame(void) { return &no_frame; }
int ui_wide_keeps_2d(void) { return 0; }
int ui_wide_list_wanted(void) { return 0; }
int ui_window_to_canvas(UiFit fit, float px, float py, float *cx, float *cy)
{
    (void)fit, (void)px, (void)py, (void)cx, (void)cy;
    return 0;
}
void settings_close(void) {}
int settings_input(const UiEvent *event) { (void)event; return 0; }
void settings_open(const SettingsStore *store) { (void)store; }
int settings_should_close(void) { return 1; }
int app_load_gameplay_settings(AppSettings *settings) { (void)settings; return 0; }
int app_save_gameplay_option(AppSettings *settings, unsigned id, int enabled)
{
    (void)settings, (void)id, (void)enabled;
    return 0;
}

static void window_event(SDL_EventType type, SDL_WindowID id)
{
    SDL_Event event = {.window = {.type = type, .windowID = id}};
    assert(SDL_PushEvent(&event));
}

static void key_down(SDL_WindowID id, SDL_Keycode key)
{
    SDL_Event event = {.key = {.type = SDL_EVENT_KEY_DOWN, .windowID = id, .key = key}};
    assert(SDL_PushEvent(&event));
}

static void button_down(SDL_WindowID id)
{
    SDL_Event event = {.button = {.type = SDL_EVENT_MOUSE_BUTTON_DOWN, .windowID = id,
                                  .button = SDL_BUTTON_LEFT, .x = 30, .y = 240}};
    assert(SDL_PushEvent(&event));
}

static void audio_removed(void)
{
    SDL_Event event = {.adevice = {.type = SDL_EVENT_AUDIO_DEVICE_REMOVED, .which = 123}};
    assert(SDL_PushEvent(&event));
}

static void check_window_events(void)
{
    assert(SDL_InitSubSystem(SDL_INIT_VIDEO));
    SDL_Window *other = SDL_CreateWindow("Other input window", 256, 384, 0);
    window = SDL_CreateWindow("Input window", 256, 384, 0);
    assert(other && window && SDL_RaiseWindow(window) && SDL_GetKeyboardFocus() == window);
    SDL_WindowID target_id = SDL_GetWindowID(window);
    SDL_WindowID other_id = SDL_GetWindowID(other);
    SDL_PumpEvents();
    SDL_FlushEvents(SDL_EVENT_FIRST, SDL_EVENT_LAST);
    ScreenLayout layout = screen_layout_make(LAYOUT_STACKED, 0);
    presented = screen_presentation_make(&layout, 256, 384, 0);
    AppSettings settings = {0};
    display_set_gameplay_settings(&settings, (GameplayOverrides){0});

    key_down(target_id, SDLK_X);
    window_event(SDL_EVENT_WINDOW_FOCUS_LOST, other_id);
    window_event(SDL_EVENT_WINDOW_CLOSE_REQUESTED, other_id);
    key_down(other_id, SDLK_Z);
    key_down(other_id, SDLK_F1);
    key_down(other_id, SDLK_ESCAPE);
    button_down(other_id);
    audio_removed();
    assert(display_frame(1, 1) == 0);
    assert(fixture_keys == 1 && fixture_touches == 0 && fixture_overlays == 0 && fixture_audio_events == 1);

    button_down(target_id);
    assert(display_frame(1, 1) == 0 && fixture_touches == 1);

    key_down(target_id, SDLK_F1);
    window_event(SDL_EVENT_WINDOW_CLOSE_REQUESTED, other_id);
    key_down(other_id, SDLK_ESCAPE);
    audio_removed();
    key_down(target_id, SDLK_ESCAPE);
    alarm(3);
    assert(display_frame(1, 1) == 0 && fixture_overlays == 1 && fixture_audio_events == 2);
    alarm(0);

    SDL_DestroyWindow(other);
    SDL_PumpEvents();
    SDL_FlushEvents(SDL_EVENT_FIRST, SDL_EVENT_LAST);
    window_event(SDL_EVENT_WINDOW_CLOSE_REQUESTED, other_id);
    window_event(SDL_EVENT_WINDOW_CLOSE_REQUESTED, target_id);
    assert(display_frame(0, 1) == -1);
    SDL_Event event;
    assert(!SDL_PeepEvents(&event, 1, SDL_PEEKEVENT, SDL_EVENT_WINDOW_CLOSE_REQUESTED,
                           SDL_EVENT_WINDOW_CLOSE_REQUESTED));
    SDL_FlushEvents(SDL_EVENT_FIRST, SDL_EVENT_LAST);
    SDL_Event quit = {.type = SDL_EVENT_QUIT};
    assert(SDL_PushEvent(&quit));
    assert(display_frame(0, 1) == -1);
    display_close();
    SDL_QuitSubSystem(SDL_INIT_VIDEO);
}

int main(void)
{
    if (!SDL_InitSubSystem(SDL_INIT_EVENTS))
        return 1;
    /* The compositor opens before the rasterizer rejects the scale. */
    if (display_open_check(RASTER_MAX_SCALE + 1) == 0 || recording_raster)
        return 1;
    if (SDL_WasInit(SDL_INIT_EVENTS | SDL_INIT_VIDEO) != SDL_INIT_EVENTS) {
        fprintf(stderr, "Display failure disturbed the caller's SDL subsystems.\n");
        return 1;
    }

    for (int attempt = 0; attempt < 2; attempt++) {
        const unsigned int scale = attempt + 1;
        if (display_open_check(scale) != 0 || !recording_raster) {
            fprintf(stderr, "Could not open the Metal display on attempt %d.\n", attempt + 1);
            return 1;
        }
        display_close();
        display_close();
        if (recording_raster || SDL_WasInit(SDL_INIT_EVENTS | SDL_INIT_VIDEO) != SDL_INIT_EVENTS) {
            fprintf(stderr, "Display close disturbed the caller's SDL subsystems.\n");
            return 1;
        }
    }
    assert(SDL_SetHintWithPriority(SDL_HINT_VIDEO_DRIVER, "missing-test-driver", SDL_HINT_OVERRIDE));
    assert(display_open(0, 1, 1, NULL, 0) == -1);
    assert(!alerts);
    assert(display_open(0, 1, 1, NULL, 1) == -1);
    assert(alerts == 1);
    assert(SDL_WasInit(SDL_INIT_EVENTS | SDL_INIT_VIDEO) == SDL_INIT_EVENTS);

    expect_window = true;
    assert(SDL_SetHintWithPriority(SDL_HINT_VIDEO_DRIVER, "dummy", SDL_HINT_OVERRIDE));
    char directory[] = "/tmp/ffta2-mappings.XXXXXX";
    assert(mkdtemp(directory));
    char path[sizeof directory + sizeof "/mappings with spaces.txt"];
    char alias[sizeof directory + sizeof "/alias.txt"];
    snprintf(path, sizeof path, "%s/mappings with spaces.txt", directory);
    snprintf(alias, sizeof alias, "%s/alias.txt", directory);
    assert(!mkfifo(path, 0600) && !symlink(path, alias));
    alarm(3);
    assert(display_open(0, 1, RASTER_MAX_SCALE + 1, alias, 1) == -1);
    alarm(0);
    assert(!unlink(path));
    assert(alerts == 2 && !recording_raster);
    assert(SDL_WasInit(SDL_INIT_EVENTS | SDL_INIT_VIDEO) == SDL_INIT_EVENTS);

    assert(SDL_InitSubSystem(SDL_INIT_GAMEPAD));
    const char guid[] = "03000000edfe00004200000001000000";
    FILE *file = fopen(path, "w");
    assert(file && fprintf(file, "%s,Fixture controller,a:b0,b:b1,platform:%s,\n", guid, SDL_GetPlatform()) > 0);
    assert(!fclose(file));
    assert(display_open(0, 1, RASTER_MAX_SCALE + 1, alias, 0) == -1);
    char *mapping = SDL_GetGamepadMappingForGUID(SDL_StringToGUID(guid));
    assert(mapping && strstr(mapping, "Fixture controller"));
    SDL_free(mapping);
    SDL_QuitSubSystem(SDL_INIT_GAMEPAD);
    assert(!unlink(alias) && !unlink(path) && !rmdir(directory));
    check_window_events();
    SDL_Quit();
    puts("Display startup, controller mapping, and SDL window events passed.");
    return 0;
}
