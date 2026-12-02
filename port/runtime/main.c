/* The headless runner (docs/native/roadmap.md Phase 2):
 *   ffta2-native --rom FILE [--frames N] [--save FILE] [--mods DIR] [--script FILE [--by-counter]] [--shot FRAME:PATH] [--gpu-check] [--window] [--audio FILE] [--card-gates FILE] [--dump ADDR:LEN[@FRAME]]...
 * Boots the game from the user's ROM and runs it for N frames (VBlanks),
 * printing a line per 60 frames and the requested memory dumps (hex) at
 * their frames. Input movies: tools/native/run_movie.py. */
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_messagebox.h>
#include <errno.h>
#include <limits.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ucontext.h>
#include <execinfo.h>

#include "arm7.h"
#include "audio_sdl.h"
#include "battle_wide.h"
#include "boot.h"
#include "card.h"
#include "context.h"
#include "gpu3d.h"
#include "events.h"
#include "file_store.h"
#include "gameplay_qol.h"
#include "io.h"
#include "io_guard.h"
#include "layout.h"
#include "launcher_sdl.h"
#include "save_hooks.h"
#include "script_mods.h"
#include "vram.h"
#include "gpu2d.h"
#include "gpu3d_raster.h"
#include "display_sdl.h"
#include "spu.h"
#include <zlib.h>
#include "window.h"
#include "ui.h"
#include "views.h"
#include "input.h"

static const char whitespace[] = " \t\r\n\v\f";
static unsigned long long max_frames = 600;

typedef struct {
    unsigned int addr, len;
    unsigned long long frame;
    bool at_end;
} Dump;
static Dump dumps[64];
static int ndumps;

/* --shot FRAME:PATH: both screens at FRAME as a PNG (256 x 384, top above bottom) */
typedef struct { unsigned long long frame; const char *path; } Shot;
/* per kind of capture option (a fixture row checks up to 32 frames) */
enum { MAX_SHOTS = 32 };
static Shot shots[MAX_SHOTS], wide_shots[MAX_SHOTS], compose_dumps[MAX_SHOTS], view_shots[MAX_SHOTS], present_shots[MAX_SHOTS],
    ram_dumps[MAX_SHOTS];
static int nshots, nwide_shots, ncompose_dumps, nview_shots, npresent_shots, nram_dumps, wide_enabled;
static int ui_mode; /* --screens wide: the one-screen views */
/* --present-shots FIRST-LAST:DIR: every frame's picture, DIR/FRAME.png */
static unsigned long long present_first = 1, present_last;
static char present_dir[400];
static unsigned int script_keys; /* the script's held keys, under any view injection */

static const char *parse_number(const char *argument, int base, unsigned long long *number)
{
    const char *start = argument + strspn(argument, whitespace);
    char *end;
    errno = 0;
    unsigned long long value = strtoull(start, &end, base);
    if (*start == '-' || end == start || errno == ERANGE)
        return NULL;
    *number = value;
    return end;
}

static int parse_shot(Shot *shot, const char *argument)
{
    unsigned long long frame;
    const char *delimiter = parse_number(argument, 0, &frame);
    if (!delimiter || *delimiter != ':' || !delimiter[1])
        return -1;
    *shot = (Shot){ .frame = frame, .path = delimiter + 1 };
    return 0;
}

static int parse_dump(Dump *dump, const char *argument)
{
    unsigned long long address, length, frame = 0;
    const char *end = parse_number(argument, 16, &address);
    if (!end || *end != ':' || address > UINT_MAX)
        return -1;
    end = parse_number(end + 1, 0, &length);
    if (!end || length > UINT_MAX || length > WINDOW_SIZE - address)
        return -1;
    bool at_end = !*end;
    if (!at_end) {
        if (*end != '@')
            return -1;
        end = parse_number(end + 1, 0, &frame);
        if (!end || *end)
            return -1;
    }
    *dump = (Dump){ .addr = (unsigned int)address, .len = (unsigned int)length,
                    .frame = frame, .at_end = at_end };
    return 0;
}

static int gpu_checks, layout_checks;

static void png_chunk(FILE *f, const char *type, const unsigned char *data, unsigned int n)
{
    unsigned char be[4] = {n >> 24, n >> 16, n >> 8, n};
    fwrite(be, 1, 4, f);
    unsigned long crc = crc32(0, (const unsigned char *)type, 4);
    fwrite(type, 1, 4, f);
    if (n) {
        crc = crc32(crc, data, n);
        fwrite(data, 1, n, f);
    }
    unsigned char c[4] = {crc >> 24, crc >> 16, crc >> 8, crc};
    fwrite(c, 1, 4, f);
}

static int write_png(const char *path, const unsigned char *rgb, unsigned int width, unsigned int height)
{
    unsigned int stride = width * 3 + 1;
    unsigned long size = (unsigned long)stride * height;
    unsigned char *raw = malloc(size);
    uLongf zn = compressBound(size);
    unsigned char *z = malloc(zn);
    if (!raw || !z) {
        free(raw);
        free(z);
        return -1;
    }
    for (unsigned int y = 0; y < height; y++) {
        raw[y * stride] = 0;
        memcpy(raw + y * stride + 1, rgb + y * width * 3, width * 3);
    }
    int status = compress(z, &zn, raw, size);
    free(raw);
    if (status != Z_OK) {
        free(z);
        return -1;
    }
    char *png = NULL;
    size_t png_size = 0;
    FILE *f = open_memstream(&png, &png_size);
    if (!f) {
        free(z);
        return -1;
    }
    fwrite("\x89PNG\r\n\x1a\n", 1, 8, f);
    unsigned char ihdr[13] = {width >> 24, width >> 16, width >> 8, width,
                              height >> 24, height >> 16, height >> 8, height, 8, 2, 0, 0, 0};
    png_chunk(f, "IHDR", ihdr, 13);
    png_chunk(f, "IDAT", z, (unsigned int)zn);
    png_chunk(f, "IEND", 0, 0);
    int error = ferror(f);
    status = fclose(f);
    free(z);
    if (error || status) {
        free(png);
        return -1;
    }
    status = file_store(path, png, png_size);
    if (status != 0)
        perror(path);
    free(png);
    return status;
}

static void write_shot(const char *path)
{
    static unsigned char rgb[GPU_W * GPU_H * 2 * 3];
    gpu2d_screens_rgb(rgb);
    if (gpu_checks) {
        if (display_verify_picture(rgb) != 0) {
            fprintf(stderr, "display: GPU check failed at %s\n", path);
            exit(2);
        }
        fprintf(stderr, "display: %s matches CPU\n", path);
    }
    if (write_png(path, rgb, GPU_W, GPU_H * 2) != 0)
        exit(2);
}

static void write_wide_shot(const char *path)
{
    static unsigned char rgb[RASTER_WIDE_MAX_PIXELS * 3];
    unsigned int width, height;
    if (display_capture_wide(rgb, &width, &height) != 0 || write_png(path, rgb, width, height) != 0) {
        fprintf(stderr, "display: wide capture failed at %s\n", path);
        exit(2);
    }
}

/* --ram-dump FRAME:PATH: main RAM (4 MiB) then the I/O registers */
static void write_ram_dump(const char *path)
{
    FILE *f = fopen(path, "wb");
    if (!f || fwrite(window_host(0x02000000u, 0x400000u), 0x400000u, 1, f) != 1 ||
        fwrite(io_regs, IO_SIZE, 1, f) != 1 || fclose(f) != 0) {
        fprintf(stderr, "RAM dump failed at %s\n", path);
        exit(2);
    }
}

/* --compose-dump FRAME:PATH: the per-layer DS pixels (gpu2d_compose_frame) */
static void write_compose_dump(const char *path)
{
    FILE *f = fopen(path, "wb");
    if (!f || fwrite(&gpu2d_compose_frame, sizeof gpu2d_compose_frame, 1, f) != 1 || fclose(f) != 0) {
        fprintf(stderr, "compose dump failed at %s\n", path);
        exit(2);
    }
}

static const unsigned char *dump_region(unsigned int addr, unsigned int len)
{
    if (!len)
        return io_regs;
    unsigned long long end = (unsigned long long)addr + len;
    if (addr >= 0x04000000u && end <= 0x04000000u + IO_SIZE)
        return io_regs + (addr - 0x04000000u);
    if (window_range_accessible(addr, len, 0))
        return window_host(addr, len);
    fprintf(stderr, "Cannot dump %u bytes at %08x from native memory\n", len, addr);
    return NULL;
}

static void dump(unsigned int addr, unsigned int len)
{
    const unsigned char *p = dump_region(addr, len);
    if (!p)
        exit(2);
    printf("dump %08x %u ", addr, len);
    for (unsigned int i = 0; i < len; i++)
        printf("%02x", p[i]);
    printf("\n");
}

/* the frame script (tools/native/run_movie.py): F keys MASK, F touch X Y | -,
 * F write ADDR HEX, F dump ADDR LEN NAME, F dumpref ADDR OFFSET LEN NAME, F pointer X Y | -,
 * F vblank COUNT, F shot PATH, F sndstatus BITS.
 * With --by-counter, F is the game's
 * own frame count (gFrameCounter) rather than the native frame: a line runs
 * at the first VBlank where the count has reached F. */
#define GAME_FRAME_COUNTER 0x02126000
#define W32(r) (*(volatile unsigned int *)(khdays_window + (r)))
static FILE *script;
static int scripted_input;
static int by_counter;
static char *pending;
static const char *pending_action;
static size_t pending_capacity, script_line;
static unsigned long long pending_frame, replay_frame;
static bool running_script;

static void script_step(unsigned long long frame);

/* with --by-counter the lines for a count run as soon as the game reaches
 * it: the main loop's wait passes through a context switch or a halt each
 * iteration, even when a VBlank is already pending (a long native iteration
 * crosses VBlanks too, so waiting for the next one is late) */
void script_poll(void)
{
    static unsigned int seen = ~0u;
    if (!by_counter || !script || running_script)
        return;
    unsigned int g = W32(GAME_FRAME_COUNTER);
    if (g != seen) {
        seen = g;
        script_step(g);
    }
}

static int hex_digit(unsigned char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    c |= 0x20;
    return c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1;
}

static bool script_uint(const char **args, int base, unsigned int *number)
{
    unsigned long long value;
    const char *end = parse_number(*args, base, &value);
    if (!end || value > UINT_MAX)
        return false;
    const char *next = end + strspn(end, whitespace);
    if (*end && end == next)
        return false;
    *args = next;
    *number = (unsigned int)value;
    return true;
}

static bool script_write(const char *args)
{
    unsigned int address;
    if (!script_uint(&args, 16, &address))
        return false;
    unsigned char bytes[64];
    size_t digits = strcspn(args, whitespace), n = digits / 2;
    if (!n || digits > 2 * sizeof bytes || (digits & 1) || n - 1 > UINT_MAX - address ||
        args[digits + strspn(args + digits, whitespace)])
        return false;
    for (size_t i = 0; i < n; i++) {
        int hi = hex_digit(args[2 * i]), lo = hex_digit(args[2 * i + 1]);
        if (hi < 0 || lo < 0)
            return false;
        bytes[i] = (unsigned char)((hi << 4) | lo);
    }
    bool registers = KHDAYS_IS_IO(address);
    unsigned int last = address + (unsigned int)(n - 1);
    if (registers != (bool)KHDAYS_IS_IO(last) || (!registers && !window_range_accessible(address, n, 1))) {
        fprintf(stderr, "Cannot write %zu bytes at %08x in native memory\n", n, address);
        return false;
    }
    for (size_t i = 0; i < n; i++)
        khdays_vstore8(address + (unsigned int)i, bytes[i]);
    return true;
}

static bool script_dump(const char *args)
{
    unsigned int address, size;
    if (!script_uint(&args, 16, &address) || !script_uint(&args, 10, &size) ||
        size > WINDOW_SIZE - address)
        return false;
    size_t name_length = strcspn(args, whitespace);
    if (!name_length || name_length > 199 || args[name_length + strspn(args + name_length, whitespace)])
        return false;

    const unsigned char *bytes = dump_region(address, size);
    if (!bytes)
        return false;
    printf("dump %08x %u ", address, size);
    for (unsigned int i = 0; i < size; i++)
        printf("%02x", bytes[i]);
    printf(" %.*s\n", (int)name_length, args);
    return true;
}

static bool script_command_is(const char *action, const char *command, const char **args)
{
    size_t length = strlen(command);
    if (strncmp(action, command, length) || (action[length] && !strchr(whitespace, action[length])))
        return false;
    *args = action + length + (action[length] != '\0');
    return true;
}

static bool run_script_action(const char *action)
{
    const char *args;
    unsigned int value;
    if (script_command_is(action, "keys", &args)) {
        if (!script_uint(&args, 10, &value) || *args)
            return false;
        script_keys = value;
        io_set_keys(value & 0x3ff);
        arm7_set_xy(value >> 10);
    } else if (script_command_is(action, "shot", &args)) {
        if (!*args)
            return false;
        /* The path occupies the rest of the line, including spaces. */
        write_shot(args);
    } else if (script_command_is(action, "sndstatus", &args)) {
        if (!script_uint(&args, 10, &value) || *args)
            return false;
        arm7_set_player_status(value);
    } else if (script_command_is(action, "vblank", &args)) {
        if (!script_uint(&args, 10, &value) || *args)
            return false;
        arm7_set_vblank(value, by_counter);
    } else if (script_command_is(action, "touch", &args)) {
        args += strspn(args, whitespace);
        if (*args == '-' && !args[1 + strspn(args + 1, whitespace)]) {
            arm7_set_touch(0, 0, 0);
        } else {
            unsigned int x, y;
            if (!script_uint(&args, 10, &x) || !script_uint(&args, 10, &y) || *args ||
                x >= GPU_W || y >= GPU_H)
                return false;
            arm7_set_touch(1, (int)x, (int)y);
        }
    } else if (script_command_is(action, "pointer", &args)) {
        /* a mouse press at canvas coordinates, or a release ("-"), in --screens wide */
        float x, y;
        UiEvent event = {UI_POINTER_UP, 0, 0, 0};
        if (sscanf(args, "%f %f", &x, &y) == 2)
            event = (UiEvent){UI_POINTER_DOWN, x, y, 0};
        else if (args[strspn(args, whitespace)] != '-')
            return false;
        if (ui_mode)
            ui_input_event(&event);
    } else if (script_command_is(action, "dumpref", &args)) {
        /* dumpref ADDR OFFSET LEN NAME: LEN bytes at (u32 at ADDR) + OFFSET */
        unsigned int a, o, n;
        char name[200];
        if (sscanf(args, "%x %x %u %199s", &a, &o, &n, name) != 4 || !window_range_accessible(a, 4, 0))
            return false;
        unsigned int base = *(const unsigned int *)window_host(a, 4);
        if (base >= 0x02000000u && base + o + n <= 0x02400000u) {
            const unsigned char *b = window_host(base + o, n);
            printf("dump %08x %u ", base + o, n);
            for (unsigned int i = 0; i < n; i++)
                printf("%02x", b[i]);
            printf(" %s\n", name);
        } else {
            printf("dump %08x 0 - %s\n", base, name);
        }
    } else if (script_command_is(action, "write", &args)) {
        return script_write(args);
    } else if (script_command_is(action, "dump", &args)) {
        return script_dump(args);
    } else {
        return false;
    }
    return true;
}

static _Noreturn void script_error(void)
{
    fprintf(stderr, "Invalid replay command on line %zu\n%s\n", script_line, pending);
    exit(2);
}

static void script_step(unsigned long long frame)
{
    if (!script)
        return;
    /* Register writes can dispatch interrupts and reach a nested replay poll.
     * Finish the current command before reading or running the next line. */
    if (running_script) {
        if (frame > replay_frame)
            replay_frame = frame;
        return;
    }
    replay_frame = frame;
    running_script = true;
    while (script) {
        if (!pending_action) {
            ssize_t length = getline(&pending, &pending_capacity, script);
            if (length < 0) {
                if (ferror(script) || !feof(script)) {
                    perror("frame script");
                    exit(2);
                }
                fclose(script);
                script = NULL;
                free(pending);
                pending = NULL;
                pending_capacity = 0;
                break;
            }
            script_line++;
            if (memchr(pending, '\0', (size_t)length))
                script_error();
            if (length && pending[length - 1] == '\n') {
                pending[--length] = '\0';
                if (length && pending[length - 1] == '\r')
                    pending[length - 1] = '\0';
            }
            const char *start = pending + strspn(pending, whitespace);
            if (!*start)
                continue;
            const char *end = parse_number(start, 10, &pending_frame);
            if (!end || *start < '0' || *start > '9')
                script_error();
            pending_action = end + strspn(end, whitespace);
            if (end == pending_action || !*pending_action)
                script_error();
        }
        unsigned long long ready = by_counter ? W32(GAME_FRAME_COUNTER) : replay_frame;
        if (pending_frame > ready)
            break;
        if (!run_script_action(pending_action))
            script_error();
        pending_action = NULL;
    }
    running_script = false;
}

static int windowed;

/* --layout-check in --screens wide: the one-screen classifier (port/ui/scene.c)
 * must agree with the stock one-screen layout's on every frame. */
static unsigned long long parity_frames, parity_mismatches;
static void scene_parity(unsigned long long frame)
{
    static const UiSub expected[] = {
        [LAYOUT_BOOT] = UI_SUB_BOOT, [LAYOUT_TITLE] = UI_SUB_TITLE, [LAYOUT_NAME] = UI_SUB_NAME,
        [LAYOUT_EVENT] = UI_SUB_EVENT, [LAYOUT_BATTLE] = UI_SUB_BATTLE, [LAYOUT_RESULTS] = UI_SUB_RESULTS,
        [LAYOUT_WORLD] = UI_SUB_WORLD, [LAYOUT_AREA] = UI_SUB_AREA, [LAYOUT_MENU] = UI_SUB_MENU,
        [LAYOUT_SAVE] = UI_SUB_SAVE, [LAYOUT_QUEST_LIST] = UI_SUB_QUEST_LIST,
        [LAYOUT_DUAL_SCREEN_EFFECT] = UI_SUB_DUAL_EFFECT, [LAYOUT_LOADING] = UI_SUB_LOADING,
        [LAYOUT_AUCTION] = UI_SUB_AUCTION, [LAYOUT_MINI_MAP] = UI_SUB_MINI_MAP, [LAYOUT_CREDITS] = UI_SUB_CREDITS,
        [LAYOUT_UNKNOWN] = UI_SUB_UNKNOWN,
    };
    LayoutKind stock = screen_layout_identify();
    UiSub sub = ui_scene()->sub, want = expected[stock];
    /* refinements main does not make: map menus, clan menu, shop, bazaar,
     * Scion and auction bidding split from menu, event, dual-screen and auction */
    int refined = (stock == LAYOUT_MENU && sub == UI_SUB_MAP_MENU) ||
                  (stock == LAYOUT_EVENT && (sub == UI_SUB_CLAN_MENU || sub == UI_SUB_SHOP || sub == UI_SUB_BAZAAR)) ||
                  (stock == LAYOUT_DUAL_SCREEN_EFFECT && sub == UI_SUB_SCION) ||
                  (stock == LAYOUT_AUCTION && sub == UI_SUB_AUCTION_BID) ||
                  (stock == LAYOUT_MENU && sub == UI_SUB_PARTY);
    parity_frames++;
    if (sub != want && !refined && parity_mismatches++ < 8)
        fprintf(stderr, "scene parity %llu: stock %d, wide %s\n", frame, stock, scene_sub_name(sub));
}

static void on_vblank(unsigned long long frame)
{
    if (layout_checks && !screen_layout_check(frame))
        exit(2);
    if (ui_mode)
        ui_vblank(frame);
    if (ui_mode && layout_checks)
        scene_parity(frame);
    if (ui_mode && ui_active_view()) {
        /* the game's UI layer stays only for a view that asks (keep_ui) */
        battle_wide_keep_hud(ui_wide_keeps_hud());
        /* wider culling changes what the game draws and its timing: only in
         * battle, exactly where the stock one-screen mode widens it */
        battle_wide_widen_culling(screen_layout_battle_active());
        battle_wide_enable(ui_wide_list_wanted());
    } else if (wide_enabled) {
        battle_wide_keep_hud(1);
        battle_wide_widen_culling(1);
        battle_wide_enable(screen_layout_battle_active());
    }
    for (int i = 0; i < npresent_shots; i++)
        if (present_shots[i].frame == frame) {
            static unsigned char rgb[1280 * 720 * 3];
            /* designed view or fallback, through the window's own render path */
            if (display_capture_view(rgb, 1280, 720) != 0 || write_png(present_shots[i].path, rgb, 1280, 720) != 0)
                exit(2);
            if (!ui_active_view())
                fprintf(stderr, "present shot %s: fallback for %s\n", present_shots[i].path, scene_sub_name(ui_scene()->sub));
        }
    if (frame >= present_first && frame <= present_last) {
        static unsigned char rgb[1280 * 720 * 3];
        char path[480];
        snprintf(path, sizeof path, "%s/%06llu.png", present_dir, frame);
        if (display_capture_view(rgb, 1280, 720) != 0 || write_png(path, rgb, 1280, 720) != 0)
            exit(2);
        fprintf(stderr, "present %llu: %s\n", frame,
                ui_active_view() ? ui_active_view()->name : "stock layout");
    }
    for (int i = 0; i < nview_shots; i++)
        if (view_shots[i].frame == frame) {
            /* the pass-through view (view_scene.c) is not a designed view */
            if (!ui_active_view() || ui_active_view()->passthrough)
                fprintf(stderr, "view shot %s: no view for %s\n", view_shots[i].path, scene_sub_name(ui_scene()->sub));
            if (canvas_write_png(ui_canvas(), view_shots[i].path) != 0)
                exit(2);
        }
    for (int i = 0; i < nwide_shots; i++)
        if (wide_shots[i].frame == frame)
            write_wide_shot(wide_shots[i].path);
    if (windowed) {
        int fast_forward = gameplay_cutscene_fast_forward_active();
        audio_set_fast_forward(fast_forward);
        int status = display_frame(!scripted_input, fast_forward);
        if (status < 0)
            exit(status == -1 && spu_finish_wave() ? 0 : 2);
        audio_update();
    }
    script_step(frame);
    if (ui_mode && scripted_input) {
        /* views drive the game with DS input over the script's own keys */
        UiInjection injection = ui_input_take(ui_scene()->sub);
        if (injection.active) {
            io_set_keys((script_keys | injection.keys) & 0x3ff);
            arm7_set_xy((script_keys | injection.keys) >> 10);
            arm7_set_touch(injection.touching, injection.x, injection.y);
        }
    }
    arm7_frame();
    for (int i = 0; i < ndumps; i++)
        if (!dumps[i].at_end && dumps[i].frame == frame)
            dump(dumps[i].addr, dumps[i].len);
    for (int i = 0; i < nshots; i++)
        if (shots[i].frame == frame)
            write_shot(shots[i].path);
    for (int i = 0; i < ncompose_dumps; i++)
        if (compose_dumps[i].frame == frame)
            write_compose_dump(compose_dumps[i].path);
    for (int i = 0; i < nram_dumps; i++)
        if (ram_dumps[i].frame == frame)
            write_ram_dump(ram_dumps[i].path);
    static long long threads_at = -2;
    if (threads_at == -2) {
        const char *t = getenv("FFTA2_THREADS_AT"); /* dump the threads at this frame */
        threads_at = t ? atoll(t) : -1;
    }
    if ((long long)frame == threads_at) {
        extern void os_dump_threads(void);
        fprintf(stderr, "threads at frame %llu:\n", frame);
        os_dump_threads();
    }
    if (frame % 60 == 0)
        fprintf(stderr, "frame %llu\n", frame);
    if (frame >= max_frames) {
        if (ui_mode && layout_checks) {
            ui_report();
            fprintf(stderr, "ui: scene parity %llu frames, %llu mismatches\n", parity_frames, parity_mismatches);
        }
        for (int i = 0; i < ndumps; i++)
            if (dumps[i].at_end)
                dump(dumps[i].addr, dumps[i].len);
        fflush(stdout);
        exit(spu_finish_wave() ? 0 : 2);
    }
}

/* VBlank work (present, views, captures, input scripts) runs on its own
 * context. The scanline clock reaches VBlank inside whatever game context
 * is waiting, so on that context's stack the work would leave bytes below
 * the game's frames that differ with the run mode, and game code reads
 * locals it never sets (UiWindow_StartChoiceRequest's choiceRow.a goes into
 * the list window): --screens ds and wide stored different values. */
static void on_vblank_call(void *frame)
{
    on_vblank(*(unsigned long long *)frame);
}

static void on_vblank_apart(unsigned long long frame)
{
    context_call_apart(on_vblank_call, &frame);
}

static void fault(int sig, siginfo_t *si, void *ctx)
{
    if (io_guard_handle(si->si_addr, ctx))
        return;
    ucontext_t *uc = ctx;
    unsigned char *a = si->si_addr;
    fprintf(stderr, "signal %d at %p", sig, si->si_addr);
    if (a >= khdays_window && a < khdays_window + WINDOW_SIZE)
        fprintf(stderr, " = DS 0x%08x", (unsigned int)(a - khdays_window));
    fprintf(stderr, " (frame %llu) pc 0x%llx\n", events_frame(), (unsigned long long)uc->uc_mcontext->__ss.__pc);
    void *frames[24];
    backtrace_symbols_fd(frames, backtrace(frames, 24), 2);
    if (getenv("FFTA2_FAULT_ABORT")) /* under a debugger: stop with the faulting frame */
        abort();
    _exit(3);
}

/* FFTA2_WATCHDOG="SECONDS ADDR:LEN ...": after SECONDS, dump and stop. */
static struct {
    unsigned int seconds;
    size_t count;
    Dump *ranges;
} watchdog_config;
static volatile sig_atomic_t watchdog_threads_ready;

static int configure_watchdog(const char *option)
{
    unsigned long long seconds;
    const char *end = parse_number(option, 10, &seconds);
    if (!end || seconds > UINT_MAX || (*end && !strchr(whitespace, *end)))
        goto invalid;

    size_t count = 0;
    const char *argument = end;
    while (*(argument += strspn(argument, whitespace))) {
        count++;
        argument += strcspn(argument, whitespace);
    }
    Dump *ranges = NULL;
    if (count) {
        char *options = strdup(end);
        ranges = calloc(count, sizeof *ranges);
        if (!options || !ranges) {
            free(options);
            free(ranges);
            fprintf(stderr, "Could not allocate watchdog ranges\n");
            return -1;
        }
        char *next;
        char *token = strtok_r(options, whitespace, &next);
        for (size_t i = 0; i < count; i++) {
            if (!token || parse_dump(&ranges[i], token) != 0 || !ranges[i].at_end) {
                free(options);
                free(ranges);
                goto invalid;
            }
            token = strtok_r(NULL, whitespace, &next);
        }
        free(options);
    }
    watchdog_config.seconds = (unsigned int)seconds;
    watchdog_config.count = count;
    watchdog_config.ranges = ranges;
    return 0;

invalid:
    fprintf(stderr, "FFTA2_WATCHDOG expects SECONDS followed by optional ADDR:LEN ranges\n");
    return -1;
}

static void watchdog(int sig)
{
    (void)sig;
    fprintf(stderr, "watchdog: frame %llu\n", events_frame());
    if (watchdog_threads_ready) {
        extern void os_dump_threads(void);
        os_dump_threads();
    } else {
        fprintf(stderr, "  thread state unavailable during startup\n");
    }
    for (size_t i = 0; i < watchdog_config.count; i++) {
        const Dump *range = &watchdog_config.ranges[i];
        const unsigned char *bytes = dump_region(range->addr, range->len);
        if (!bytes)
            continue;
        fprintf(stderr, "  %08x:", range->addr);
        for (unsigned int j = 0; j < range->len; j++)
            fprintf(stderr, "%s%02x", j % 4 ? "" : " ", bytes[j]);
        fprintf(stderr, "\n");
    }
    _exit(4);
}

static void aborted(int sig)
{
    (void)sig;
    fprintf(stderr, "abort (frame %llu)\n", events_frame());
    void *frames[32];
    backtrace_symbols_fd(frames, backtrace(frames, 32), 2);
    _exit(5);
}

static void game(void *arg)
{
    (void)arg;
    boot_entry();
}

int main(int argc, char **argv)
{
    const char *rom = NULL, *save = NULL, *wave = NULL, *mappings = NULL;
    const char *mods = NULL;
    int one_screen = -1, volume = -1, render_scale = -1, wide_scale = -1, frame_limit = 0;
    int app = argc == 1;
    static AppSettings settings;
    GameplayOverrides gameplay_cli = {0};
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--rom") && i + 1 < argc) rom = argv[++i];
        else if (!strcmp(argv[i], "--frames") && i + 1 < argc) {
            const char *end = parse_number(argv[++i], 0, &max_frames);
            if (!end || *end) {
                fprintf(stderr, "--frames expects a nonnegative frame count\n");
                return 2;
            }
            frame_limit = 1;
        }
        else if (!strcmp(argv[i], "--mods") && i + 1 < argc) mods = argv[++i];
        else if (!strcmp(argv[i], "--save") && i + 1 < argc) save = argv[++i];
        else if (!strcmp(argv[i], "--audio") && i + 1 < argc) wave = argv[++i];
        else if (!strcmp(argv[i], "--script") && i + 1 < argc) {
            const char *path = argv[++i];
            FILE *input = file_open_regular(path, NULL);
            if (!input) {
                perror(path);
                return 2;
            }
            if (script)
                fclose(script);
            script = input;
            scripted_input = 1;
        }
        else if (!strcmp(argv[i], "--by-counter")) by_counter = 1;
        else if (!strcmp(argv[i], "--window")) windowed = 1;
        else if (!strcmp(argv[i], "--app")) app = 1;
        else if (!strcmp(argv[i], "--gamepad-mappings") && i + 1 < argc) mappings = argv[++i];
        else if (!strcmp(argv[i], "--volume") && i + 1 < argc) {
            const char *level = argv[++i];
            char *end;
            long value = strtol(level, &end, 10);
            if (end == level || *end || value < 0 || value > 100) {
                fprintf(stderr, "--volume expects an integer from 0 to 100\n");
                return 2;
            }
            volume = (int)value;
        }
        else if ((!strcmp(argv[i], "--render-scale") || !strcmp(argv[i], "--wide-render-scale")) && i + 1 < argc) {
            const char *option = argv[i];
            const char *scale = argv[++i];
            char *end;
            long value = strtol(scale, &end, 10);
            if (end == scale || *end || value < 1 || value > RASTER_MAX_SCALE) {
                fprintf(stderr, "%s expects an integer from 1 to %d\n", option, RASTER_MAX_SCALE);
                return 2;
            }
            if (!strcmp(option, "--wide-render-scale"))
                wide_scale = (int)value;
            else
                render_scale = (int)value;
        }
        else if (!strcmp(argv[i], "--gpu-check")) gpu_checks = 1;
        else if (!strcmp(argv[i], "--layout-check")) layout_checks = 1;
        else if (!strcmp(argv[i], "--screens") && i + 1 < argc) {
            const char *mode = argv[++i];
            if (!strcmp(mode, "one")) one_screen = 1;
            else if (!strcmp(mode, "wide")) one_screen = 2;
            else if (!strcmp(mode, "ds")) one_screen = 0;
            else {
                fprintf(stderr, "--screens expects wide, one or ds\n");
                return 2;
            }
        }
        else if (!strcmp(argv[i], "--card-gates") && i + 1 < argc) {
            if (card_load_gates(argv[++i]) != 0)
                return 2;
        }
        else if (!strcmp(argv[i], "--shot") && i + 1 < argc && nshots < MAX_SHOTS) {
            if (parse_shot(&shots[nshots++], argv[++i]) != 0) {
                fprintf(stderr, "--shot FRAME:PATH\n");
                return 2;
            }
        }
        else if (!strcmp(argv[i], "--present-shots") && i + 1 < argc) {
            if (sscanf(argv[++i], "%llu-%llu:%399s", &present_first, &present_last, present_dir) != 3 ||
                present_last < present_first) {
                fprintf(stderr, "--present-shots FIRST-LAST:DIR\n");
                return 2;
            }
        }
        else if (!strcmp(argv[i], "--present-shot") && i + 1 < argc && npresent_shots < MAX_SHOTS) {
            if (parse_shot(&present_shots[npresent_shots++], argv[++i]) != 0) {
                fprintf(stderr, "--present-shot FRAME:PATH\n");
                return 2;
            }
        }
        else if (!strcmp(argv[i], "--view-shot") && i + 1 < argc && nview_shots < MAX_SHOTS) {
            if (parse_shot(&view_shots[nview_shots++], argv[++i]) != 0) {
                fprintf(stderr, "--view-shot FRAME:PATH\n");
                return 2;
            }
        }
        else if (!strcmp(argv[i], "--ram-dump") && i + 1 < argc && nram_dumps < MAX_SHOTS) {
            if (parse_shot(&ram_dumps[nram_dumps++], argv[++i]) != 0) {
                fprintf(stderr, "--ram-dump FRAME:PATH\n");
                return 2;
            }
        }
        else if (!strcmp(argv[i], "--compose-dump") && i + 1 < argc && ncompose_dumps < MAX_SHOTS) {
            if (parse_shot(&compose_dumps[ncompose_dumps++], argv[++i]) != 0) {
                fprintf(stderr, "--compose-dump FRAME:PATH\n");
                return 2;
            }
        }
        else if (!strcmp(argv[i], "--wide-shot") && i + 1 < argc && nwide_shots < MAX_SHOTS) {
            if (parse_shot(&wide_shots[nwide_shots++], argv[++i]) != 0) {
                fprintf(stderr, "--wide-shot FRAME:PATH\n");
                return 2;
            }
        }
        else if (!strcmp(argv[i], "--dump") && i + 1 < argc && ndumps < 64) {
            if (parse_dump(&dumps[ndumps], argv[++i]) != 0) {
                fprintf(stderr, "--dump expects ADDR:LEN[@FRAME] within the 32-bit address range\n");
                return 2;
            }
            ndumps++;
        } else if (gameplay_parse_option(argv[i], &gameplay_cli)) {
            continue;
        } else {
            fprintf(stderr, "unknown or repeated option: %s\n", argv[i]);
            fprintf(stderr, "usage: %s [--app | --rom FILE] [--window] [--screens wide|one|ds] [--view-shot FRAME:PATH] [--present-shot FRAME:PATH] [--present-shots FIRST-LAST:DIR] [--frames N]"
                            " [--render-scale N] [--wide-render-scale N] [--save FILE] [--mods DIR] [--volume PCT] [--gamepad-mappings FILE]"
                            " [--player-initiative-ties] [--protect-limited-stock] [--protect-ready-bazaar-loot]"
                            " [--protect-rare-consumable-sales] [--protect-unlisted-equipment-sales]"
                            " [--shop-consumable-top-up] [--double-ap]"
                            " [--continue-ap-training] [--protect-dispatched-units] [--protect-training-units]"
                            " [--longer-quest-deadlines] [--longer-quest-offers] [--shorter-quest-retries]"
                            " [--preserve-optimize-abilities] [--optimize-for-ability-training] [--swap-job-ability-sets]"
                            " [--find-training-gear]"
                            " [--auto-advance-battle-banner]"
                            " [--prioritize-unowned-auction-prizes] [--shorter-dispatches] [--suggest-dispatch-lead]"
                            " [--accurate-dispatch-scoring]"
                            " [--guard-friendly-basic-attacks] [--protect-last-rare-consumable]"
                            " [--restore-target-cursor] [--snap-battle-cursor-to-unit] [--cycle-attack-targets] [--face-nearest-enemy]"
                            " [--cycle-unplaced-deployment-units]"
                            " [--faster-battle-animations] [--fast-text] [--skip-cutscenes] [--remember-cursor]"
                            " [--remember-party-unit]"
                            " [--no-FLAG] [--audio FILE] [--layout-check] [--shot FRAME:PATH] [--wide-shot FRAME:PATH] [--dump ADDR:LEN[@FRAME]]\n",
                    argv[0]);
            return 2;
        }
    }
    const char *watchdog_option = getenv("FFTA2_WATCHDOG");
    if (watchdog_option && *watchdog_option && configure_watchdog(watchdog_option) != 0)
        return 2;
    /* Register before display and audio so their cleanup runs first. */
    if ((app || windowed || gpu_checks || nwide_shots) && atexit(SDL_Quit) != 0) {
        fprintf(stderr, "Could not register SDL cleanup.\n");
        return 2;
    }
    if (app || (windowed && !rom)) {
        int status = app_prepare(&settings, rom, save, mappings, one_screen, volume, render_scale, wide_scale);
        if (status)
            return status > 0 ? 0 : 2;
        windowed = 1;
        save = settings.save;
        if (!mods)
            mods = settings.mods;
        mappings = settings.mappings[0] ? settings.mappings : NULL;
        one_screen = settings.one_screen;
        ui_mode = one_screen == 2;
        volume = settings.volume;
        render_scale = settings.render_scale;
        wide_scale = settings.wide_scale;
    } else {
        if (!rom || card_load_game(rom) != 0) {
            if (!rom)
                fprintf(stderr, "--rom FILE: the user's FFTA2 (USA) ROM\n");
            return 2;
        }
        if (windowed && !scripted_input)
            app_load_gameplay_settings(&settings);
        if (!save)
            save = "build/native/ffta2.sav";
        if (one_screen < 0)
            one_screen = 0;
        ui_mode = one_screen == 2;
        if (volume < 0)
            volume = 100;
        if (render_scale < 0)
            render_scale = RASTER_DEFAULT_SCALE;
        if (wide_scale < 0)
            wide_scale = RASTER_WIDE_SCALE;
    }
    int show_alert = windowed && !scripted_input && !frame_limit;
    /* Hold the descriptor until the process exits, including on a signal. */
    if (*save && file_store_lock(save) < 0) {
        int error = errno;
        const char *message = error == EWOULDBLOCK ? "Another native session is using this save."
            : "Could not lock the save. Check that its directory exists and is writable.";
        fprintf(stderr, "%s: %s (%s)\n", save, message, strerror(error));
        if (show_alert)
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Cartridge save", message, NULL);
        return 2;
    }
    setvbuf(stdout, 0, _IOLBF, 0); /* a checkpoint's dump survives a later abort */
    static char altstack[1 << 16];
    stack_t ss = {.ss_sp = altstack, .ss_size = sizeof altstack};
    sigaltstack(&ss, 0);
    struct sigaction sa = {0};
    sa.sa_sigaction = fault;
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
    sigaction(SIGBUS, &sa, 0);
    sigaction(SIGSEGV, &sa, 0);
    struct sigaction ab = {0};
    ab.sa_handler = aborted;
    ab.sa_flags = SA_ONSTACK;
    sigaction(SIGABRT, &ab, 0);
    if (watchdog_config.seconds) {
        struct sigaction timeout = {0};
        timeout.sa_handler = watchdog;
        timeout.sa_flags = SA_ONSTACK;
        if (sigaction(SIGALRM, &timeout, NULL) != 0) {
            perror("watchdog");
            return 2;
        }
        alarm(watchdog_config.seconds);
    }
    if (windowed) {
        if (display_open(one_screen, render_scale, wide_scale, mappings, show_alert) != 0)
            return 2;
        if (gpu_checks && display_open_check(wide_scale) != 0)
            return 2;
        atexit(display_close);
        display_set_gameplay_settings(&settings, gameplay_cli);
        if (!frame_limit)
            max_frames = ~0ull >> 1;
    } else if (gpu_checks || nwide_shots || npresent_shots || present_last) {
        if (display_open_check(wide_scale) != 0)
            return 2;
        atexit(display_close);
    }
    if (window_init() || boot_map() || vram_init() || boot_load())
        return 2;
    extern void functions_init(void);
    functions_init();
    save_hooks_install(save);
    script_mods_install(mods ? mods : "mods");
    GameplayOverrides saved_gameplay = scripted_input ? (GameplayOverrides){0} : settings.gameplay;
    gameplay_apply_options(gameplay_resolve_options(saved_gameplay, gameplay_cli));
    io_reset();
    wide_enabled = nwide_shots || (windowed && one_screen) || ui_mode;
    if (ui_mode)
        views_register();
    if (wide_enabled)
        battle_wide_install();
    if (arm7_reset(save, windowed || wave || getenv("FFTA2_NATIVE_SOUND")) ||
        (wave && !spu_open_wave(wave)))
        return 2;
    if (windowed)
        audio_open(volume);
    context_init();
    events_on_vblank = on_vblank_apart;
    gpu3d_call_apart = context_call_apart;
    Context *g = context_create(game, 0, 0x200000);
    watchdog_threads_ready = 1;
    context_switch(g);
    return spu_finish_wave() ? 0 : 2;
}
