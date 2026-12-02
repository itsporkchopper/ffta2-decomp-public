/* kit_preview ROM SCENE.kit [NAME=VALUE ...] [--frames N] [--shot OUT.png] [--press KEYS]
 *
 * A live window on a kit scene file (kit_scene.h, kit_template.h): the
 * file is drawn every frame with the running tick and is read again
 * whenever it changes on disk, so a UI is composed by editing text and
 * watching. The 640 x 360 canvas is shown at the largest whole multiple
 * that fits the window.
 *
 *   Space        pause or resume the tick
 *   , and .      step one tick back or forward (while paused)
 *   R            restart from tick 0 and clear the counters
 *   P            save build/native/kit/preview-TICK.png
 *   Esc          quit
 *
 * The scene can react to input through these variables:
 *   key_up key_down key_left key_right key_a key_b   1 while held
 *     (arrow keys; X or Return is a, Z or Backspace is b, as the port's
 *     keyboard hints show them)
 *   count_v count_h   presses of down minus up, right minus left
 *   press_a press_b   presses so far
 *   mouse_x mouse_y   the pointer in canvas pixels; mouse_down 1 while held
 *   paused            1 while paused
 * so "cursor 20 $(40 + 16 * loop(count_v, 4))" is a working menu cursor.
 *
 * It also runs one menu in one window with the game's rules (kit_ui.h:
 * key repeat, wrap only on a fresh press, confirm refused on a disabled
 * item, cancel closes the window, confirm opens it again; Page Up, Page
 * Down and the wheel page and scroll), and plays its sounds:
 *   menu_selected menu_first    the selected item and the first row in view
 *   menu_confirmed              the item last confirmed, -1 none yet
 *   menu_refused                confirms refused on a disabled item so far
 *   menu_shown menu_open        the window is drawn at all; it shows content
 *   menu_scale                  its scale of 4096 while opening and closing
 * Size it with menu_items=N [menu_columns=N] [menu_visible=N]
 * [menu_disabled=MASK] on the command line (default 4 items, one column).
 *
 * --press LIST plays keys without a keyboard, one every 8 frames: a
 * comma-separated list of up down left right a b pgup pgdn (or - to wait),
 * and prints the menu's state at the end.
 *
 * --frames N draws N frames and quits (with SDL_VIDEODRIVER=dummy, a
 * headless check); --shot writes the last frame as a PNG. */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "kit.h"
#include "kit_draw.h"
#include "kit_screen.h"
#include "kit_template.h"
#include "kit_ui.h"

enum { MAX_VARS = 96, BUILT_IN = 21 };

static Canvas canvas;
static KitVar vars[MAX_VARS];
static char values[BUILT_IN][16];

static void set(int i, const char *name, int v)
{
    snprintf(values[i], sizeof values[i], "%d", v);
    vars[i].name = name;
    vars[i].value = values[i];
}

static long long changed_at(const char *path)
{
    struct stat st;
    if (stat(path, &st) != 0)
        return -1;
    return (long long)st.st_mtimespec.tv_sec * 1000000000LL + st.st_mtimespec.tv_nsec + st.st_size;
}

int main(int argc, char **argv)
{
    const char *rom = NULL, *scene = NULL, *shot = NULL, *script = NULL;
    int nvars = BUILT_IN, frames = 0;
    for (int i = 1; i < argc; i++) {
        char *eq = strchr(argv[i], '=');
        if (strcmp(argv[i], "--frames") == 0 && i + 1 < argc)
            frames = atoi(argv[++i]);
        else if (strcmp(argv[i], "--shot") == 0 && i + 1 < argc)
            shot = argv[++i];
        else if (strcmp(argv[i], "--press") == 0 && i + 1 < argc)
            script = argv[++i];
        else if (!rom)
            rom = argv[i];
        else if (!scene)
            scene = argv[i];
        else if (eq && eq != argv[i] && nvars < MAX_VARS) {
            *eq = 0;
            vars[nvars].name = argv[i], vars[nvars].value = eq + 1, nvars++;
        }
    }
    if (!rom || !scene) {
        fprintf(stderr, "usage: kit_preview ROM SCENE.kit [NAME=VALUE ...] [--frames N] [--shot OUT.png] [--press KEYS]\n");
        return 2;
    }
    if (kit_open(rom) != 0) {
        fprintf(stderr, "kit_preview: cannot open %s\n", rom);
        return 1;
    }
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        fprintf(stderr, "kit_preview: %s\n", SDL_GetError());
        return 1;
    }
    SDL_Window *window = SDL_CreateWindow("kit_preview", UI_W * 2, UI_H * 2, SDL_WINDOW_RESIZABLE);
    SDL_Renderer *renderer = window ? SDL_CreateRenderer(window, NULL) : NULL;
    SDL_Texture *texture = renderer ? SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING, UI_W, UI_H) : NULL;
    if (!texture) {
        fprintf(stderr, "kit_preview: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);
    SDL_SetRenderVSync(renderer, 1);

    unsigned int tick = 0;
    int paused = 0, count_v = 0, count_h = 0, press_a = 0, press_b = 0, running = 1, drawn = 0, last_failed = -2;
    int held[8] = {0}, mouse_x = 0, mouse_y = 0, mouse_down = 0, wheel = 0;
    int items = 4, columns = 1, visible = 0, confirmed = -1, refused = 0;
    unsigned long long disabled = 0;
    for (int i = BUILT_IN; i < nvars; i++) {
        if (strcmp(vars[i].name, "menu_items") == 0)
            items = atoi(vars[i].value);
        else if (strcmp(vars[i].name, "menu_columns") == 0)
            columns = atoi(vars[i].value);
        else if (strcmp(vars[i].name, "menu_visible") == 0)
            visible = atoi(vars[i].value);
        else if (strcmp(vars[i].name, "menu_disabled") == 0)
            disabled = strtoull(vars[i].value, NULL, 0);
    }
    KitInput input;
    KitMenu menu;
    KitWindowState state;
    memset(&input, 0, sizeof input), memset(&state, 0, sizeof state);
    kit_menu_init(&menu, items, visible, columns);
    menu.disabled_bits = disabled;
    kit_window_state_open(&state, 0);
    int scripted = -1;
    long long seen = -2;
    char error[256] = "", title[384];
    Uint64 next = SDL_GetTicksNS();
    while (running) {
        SDL_Event e;
        int save = 0;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT)
                running = 0;
            else if (e.type == SDL_EVENT_KEY_DOWN || e.type == SDL_EVENT_KEY_UP) {
                int down = e.type == SDL_EVENT_KEY_DOWN, first = down && !e.key.repeat, which = -1;
                switch (e.key.key) {
                case SDLK_UP: which = 0; break;
                case SDLK_DOWN: which = 1; break;
                case SDLK_LEFT: which = 2; break;
                case SDLK_RIGHT: which = 3; break;
                case SDLK_X: case SDLK_RETURN: which = 4; break;
                case SDLK_Z: case SDLK_BACKSPACE: which = 5; break;
                case SDLK_PAGEUP: which = 6; break;
                case SDLK_PAGEDOWN: which = 7; break;
                case SDLK_ESCAPE: running = !down; break;
                case SDLK_SPACE: paused ^= first; break;
                case SDLK_R:
                    if (first) {
                        tick = 0, count_v = count_h = press_a = press_b = 0, confirmed = -1, refused = 0;
                        memset(&input, 0, sizeof input), memset(&state, 0, sizeof state);
                        kit_menu_init(&menu, items, visible, columns);
                        menu.disabled_bits = disabled;
                        kit_window_state_open(&state, 0);
                    }
                    break;
                case SDLK_P: save = first; break;
                case SDLK_COMMA: if (down && paused && tick > 0) tick--; break;
                case SDLK_PERIOD: if (down && paused) tick++; break;
                default: break;
                }
                if (which >= 0) {
                    held[which] = down;
                    if (down) { /* repeats count: holding a direction walks a menu */
                        count_v += which == 1 ? 1 : which == 0 ? -1 : 0;
                        count_h += which == 3 ? 1 : which == 2 ? -1 : 0;
                    }
                    press_a += first && which == 4;
                    press_b += first && which == 5;
                }
            } else if (e.type == SDL_EVENT_MOUSE_MOTION || e.type == SDL_EVENT_MOUSE_BUTTON_DOWN || e.type == SDL_EVENT_MOUSE_BUTTON_UP) {
                int ww = 0, wh = 0;
                SDL_GetWindowSize(window, &ww, &wh);
                UiRect dst;
                int scale = kit_output_scale(ww, wh, &dst);
                float mx = e.type == SDL_EVENT_MOUSE_MOTION ? e.motion.x : e.button.x;
                float my = e.type == SDL_EVENT_MOUSE_MOTION ? e.motion.y : e.button.y;
                mouse_x = ((int)mx - dst.x) / (scale > 0 ? scale : 1);
                mouse_y = ((int)my - dst.y) / (scale > 0 ? scale : 1);
                if (e.type != SDL_EVENT_MOUSE_MOTION)
                    mouse_down = e.type == SDL_EVENT_MOUSE_BUTTON_DOWN;
            } else if (e.type == SDL_EVENT_MOUSE_WHEEL)
                wheel += e.wheel.y > 0 ? -1 : e.wheel.y < 0 ? 1 : 0;
        }
        /* --press: the next key of the list goes down for 4 frames out of every 8 */
        if (script) {
            static const char *const names[8] = {"up", "down", "left", "right", "a", "b", "pgup", "pgdn"};
            if (scripted >= 0)
                held[scripted] = 0, scripted = -1;
            if (drawn % 8 < 4) {
                const char *p = script;
                for (int skip = drawn / 8; skip > 0 && p; skip--)
                    p = strchr(p, ',') ? strchr(p, ',') + 1 : NULL;
                for (int k = 0; p && k < 8; k++) {
                    size_t n = strlen(names[k]);
                    if (strncmp(p, names[k], n) == 0 && (p[n] == ',' || p[n] == 0))
                        scripted = k;
                }
                if (scripted >= 0) {
                    if (drawn % 8 == 0) {
                        count_v += scripted == 1 ? 1 : scripted == 0 ? -1 : 0, count_h += scripted == 3 ? 1 : scripted == 2 ? -1 : 0;
                        press_a += scripted == 4, press_b += scripted == 5;
                    }
                    held[scripted] = 1;
                }
            }
        }
        /* the menu and its window, by the game's rules */
        if (!paused) {
            static const unsigned int bits[8] = {KIT_KEY_UP, KIT_KEY_DOWN, KIT_KEY_LEFT, KIT_KEY_RIGHT, KIT_KEY_CONFIRM, KIT_KEY_CANCEL,
                                                 KIT_KEY_PAGE_PREV, KIT_KEY_PAGE_NEXT};
            unsigned int keys = 0;
            for (int k = 0; k < 8; k++)
                keys |= held[k] ? bits[k] : 0;
            kit_input_pointer(&input, mouse_x, mouse_y, mouse_down, wheel);
            wheel = 0;
            kit_input_step(&input, keys, tick);
            kit_window_state_step(&state, tick);
            if (kit_window_state_content(&state)) {
                KitMenuEvent ev = kit_menu_step(&menu, &input);
                kit_ui_play(ev.sound);
                if (ev.confirmed)
                    confirmed = ev.item;
                refused += ev.refused;
                if (ev.cancelled)
                    kit_ui_play(kit_window_state_close(&state, tick));
            } else if (state.phase == KIT_WINDOW_CLOSED && (input.pressed & KIT_KEY_CONFIRM))
                kit_ui_play(kit_window_state_open(&state, tick));
        }
        set(0, "key_up", held[0]), set(1, "key_down", held[1]), set(2, "key_left", held[2]), set(3, "key_right", held[3]);
        set(4, "key_a", held[4]), set(5, "key_b", held[5]), set(6, "count_v", count_v), set(7, "count_h", count_h);
        set(8, "press_a", press_a), set(9, "press_b", press_b), set(10, "mouse_x", mouse_x), set(11, "mouse_y", mouse_y);
        set(12, "mouse_down", mouse_down), set(13, "paused", paused);
        set(14, "menu_selected", menu.selected), set(15, "menu_first", menu.first), set(16, "menu_confirmed", confirmed);
        set(17, "menu_refused", refused), set(18, "menu_shown", kit_window_state_drawn(&state, tick));
        set(19, "menu_open", kit_window_state_content(&state)), set(20, "menu_scale", kit_window_state_scale(&state, tick));

        canvas_clear(&canvas, UI_RGBA(24, 26, 34, 255));
        int failed = kit_template_draw_file(&canvas, KIT_ALL, scene, vars, nvars, tick, error, sizeof error);
        long long now = changed_at(scene);
        if (now != seen || failed != last_failed) {
            if (failed < 0)
                fprintf(stderr, "kit_preview: cannot read %s\n", scene);
            else if (failed)
                fprintf(stderr, "kit_preview: %d line(s) failed; first: %s\n", failed, error);
            else if (now != seen && seen != -2)
                fprintf(stderr, "kit_preview: reloaded %s\n", scene);
            seen = now, last_failed = failed;
        }
        snprintf(title, sizeof title, "kit_preview  tick %u%s%s%s", tick, paused ? "  paused" : "", failed > 0 ? "  FAILED: " : "",
                 failed > 0 ? error : failed < 0 ? "  cannot read the scene" : "");
        SDL_SetWindowTitle(window, title);
        if (save) {
            char path[128];
            snprintf(path, sizeof path, "build/native/kit/preview-%u.png", tick);
            fprintf(stderr, "kit_preview: %s %s\n", kit_canvas_write_png(&canvas, KIT_ALL, path) == 0 ? "wrote" : "cannot write", path);
        }
        int ww = 0, wh = 0;
        SDL_GetWindowSize(window, &ww, &wh);
        UiRect dst;
        kit_output_scale(ww, wh, &dst);
        SDL_FRect where = {(float)dst.x, (float)dst.y, (float)dst.w, (float)dst.h};
        SDL_UpdateTexture(texture, NULL, canvas.px, UI_W * 4);
        SDL_SetRenderDrawColor(renderer, 8, 8, 12, 255);
        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, texture, NULL, &where);
        SDL_RenderPresent(renderer);
        drawn++;
        if (frames > 0 && drawn >= frames)
            running = 0;
        if (!paused)
            tick++;
        /* 60 ticks a second whatever the display's rate (a dummy driver has none) */
        next += 1000000000ULL / 60;
        Uint64 clock = SDL_GetTicksNS();
        if (frames > 0)
            next = clock;
        else if (next > clock)
            SDL_DelayNS(next - clock);
        else if (clock - next > 250000000ULL)
            next = clock;
    }
    int rc = 0;
    if (script) /* what the scripted keys came to, for a check to read */
        printf("menu_selected=%d menu_first=%d menu_confirmed=%d menu_refused=%d menu_open=%d\n", menu.selected, menu.first, confirmed, refused,
               kit_window_state_content(&state));
    if (shot && kit_canvas_write_png(&canvas, KIT_ALL, shot) != 0) {
        fprintf(stderr, "kit_preview: cannot write %s\n", shot);
        rc = 1;
    }
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return rc ? rc : last_failed != 0;
}
