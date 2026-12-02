/* The window (--window): both screens, top above bottom, presented each
 * VBlank through SDL GPU on Metal and paced to the DS's
 * 59.8261 Hz. The keyboard and first connected gamepad control the DS
 * buttons. The left mouse button controls the bottom touch screen.
 *
 * Keys: arrows = D-pad, X = A, Z = B, S = X, A = Y, Q = L, W = R,
 * Return = START, Right Shift or Backspace = SELECT, Escape quits.
 * Gamepad face buttons use their DS positions. Back is SELECT.
 * The D-pad or left stick controls directions. */
#include "display_sdl.h"

#include <SDL3/SDL.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "arm7.h"
#include "audio_sdl.h"
#include "battle_wide.h"
#include "compose_msl.h"
#include "file_store.h"
#include "gamepad_sdl.h"
#include "gameplay_overlay.h"
#include "gpu2d.h"
#include "gpu3d.h"
#include "io.h"
#include "keyboard_sdl.h"
#include "layout.h"
#include "mouse_touch_sdl.h"
#include "present_metal.h"
#include "raster_metal.h"
#include "present_fit.h"
#include "ui.h"
#include "input.h"
#include "settings.h"
#include "widgets.h"

#define STACKED_SCALE 2
#define STACKED_HEIGHT (GPU_H * 2)

static SDL_InitFlags display_subsystems;
static SDL_Window *window;
static SDL_GPUDevice *device;
static SDL_GPUTexture *screens, *window_screens, *screen_wide, *canvas_texture;
static SDL_GPUComputePipeline *compositor, *wide_compositor;
static MetalPresenter presenter;
static SDL_GPUBuffer *frame_input;
static SDL_GPUTransferBuffer *upload, *readback, *wide_readback, *canvas_upload;
static int window_claimed;
static GamepadInput gamepad;
static Uint64 next_frame_ns;
static int fast_forwarding;
static unsigned int frames_since_present;
static int one_screen;
static KeyboardInput keyboard;
static MouseTouch mouse_touch;
static AppSettings *app_settings;
static GameplayOverrides gameplay_cli;
static unsigned int window_scale, battle_scale;
static ScreenLayout current_layout;
static ScreenPresentation presented;

_Static_assert(sizeof(ComposePixel) == 16 && sizeof(ComposeLine) == 36 &&
               COMPOSE_WIDTH == GPU_W && COMPOSE_HEIGHT == GPU_H, "Metal composition layout");

/* The hint glyphs' layout for PAD: what SDL says is printed on its south
 * button (the DS's B, gamepad_sdl.c bindings). */
static UiPadLayout pad_layout(SDL_Gamepad *pad)
{
    switch (pad ? SDL_GetGamepadButtonLabel(pad, SDL_GAMEPAD_BUTTON_SOUTH) : SDL_GAMEPAD_BUTTON_LABEL_UNKNOWN) {
    case SDL_GAMEPAD_BUTTON_LABEL_A: return UI_PAD_XBOX;
    case SDL_GAMEPAD_BUTTON_LABEL_B: return UI_PAD_NINTENDO;
    case SDL_GAMEPAD_BUTTON_LABEL_CROSS: return UI_PAD_PLAYSTATION;
    default: return UI_PAD_DS;
    }
}

static void gamepad_used(SDL_JoystickID which)
{
    ui_set_device(UI_DEVICE_GAMEPAD);
    SDL_Gamepad *pad = SDL_GetGamepadFromID(which);
    ui_set_pad_layout(pad_layout(pad ? pad : gamepad.device));
}

static int open_compositor(unsigned int scale, unsigned int wide_scale)
{
    battle_scale = wide_scale;
    device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_MSL, false, "metal");
    if (!device)
        return -1;
    SDL_GPUComputePipelineCreateInfo kernel = {
        .code = compose_msl, .code_size = sizeof compose_msl, .entrypoint = "compose_picture",
        .format = SDL_GPU_SHADERFORMAT_MSL, .num_readonly_storage_buffers = 1,
        .num_readonly_storage_textures = 1, .num_readwrite_storage_textures = 1, .num_uniform_buffers = 1,
        .threadcount_x = 8, .threadcount_y = 8, .threadcount_z = 1,
    };
    SDL_GPUTextureCreateInfo image = {
        .type = SDL_GPU_TEXTURETYPE_2D, .format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM,
        .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COMPUTE_STORAGE_WRITE,
        .width = GPU_W, .height = STACKED_HEIGHT,
        .layer_count_or_depth = 1, .num_levels = 1,
    };
    const SDL_GPUBufferCreateInfo input = {
        .usage = SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_READ, .size = sizeof(ComposeFrame),
    };
    const SDL_GPUTransferBufferCreateInfo transfer = {
        .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, .size = sizeof(ComposeFrame),
    };
    compositor = SDL_CreateGPUComputePipeline(device, &kernel);
    if (!compositor)
        return -1;
    kernel.entrypoint = "compose_wide_picture";
    wide_compositor = SDL_CreateGPUComputePipeline(device, &kernel);
    if (!wide_compositor)
        return -1;
    screens = SDL_CreateGPUTexture(device, &image);
    if (!screens)
        return -1;
    image.width *= scale;
    image.height *= scale;
    window_screens = SDL_CreateGPUTexture(device, &image);
    if (!window_screens)
        return -1;
    image.width = raster_wide_width(battle_scale);
    image.height = GPU_H * battle_scale;
    screen_wide = SDL_CreateGPUTexture(device, &image);
    if (!screen_wide)
        return -1;
    frame_input = SDL_CreateGPUBuffer(device, &input);
    if (!frame_input)
        return -1;
    upload = SDL_CreateGPUTransferBuffer(device, &transfer);
    return upload ? 0 : -1;
}

static bool open_display_subsystems(SDL_InitFlags flags)
{
    if (!SDL_InitSubSystem(flags))
        return false;
    display_subsystems = flags;
    return true;
}

static int display_start_failed(int show_alert)
{
    const char *detail = SDL_GetError();
    fprintf(stderr, "display: %s\n", detail);
    if (show_alert) {
        char message[512];
        snprintf(message, sizeof message, "FFTA2 Native could not open its display.\n\n%s", detail);
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Display unavailable", message, window);
    }
    display_close();
    return -1;
}

int display_open_check(unsigned int wide_scale)
{
    if ((device || (open_display_subsystems(SDL_INIT_VIDEO) && open_compositor(1, wide_scale) == 0)) &&
        raster_metal_open(device, 1, wide_scale) == 0)
        return 0;
    return display_start_failed(0);
}

static int load_gamepad_mappings(const char *path)
{
    size_t size;
    void *bytes = file_read_regular(path, &size);
    if (!bytes) {
        SDL_SetError("%s", strerror(errno));
        return -1;
    }
    int count = 0;
    if (size) {
        SDL_IOStream *input = SDL_IOFromConstMem(bytes, size);
        count = input ? SDL_AddGamepadMappingsFromIO(input, true) : -1;
    }
    free(bytes);
    return count;
}

int display_open(int use_one_screen, unsigned int scale, unsigned int wide_scale,
                 const char *mappings, int show_alert)
{
    if (display_subsystems) {
        fprintf(stderr, "display: already open\n");
        return -1;
    }
    /* Keep the sampled controller state current. Only the focused window uses it. */
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    if (!open_display_subsystems(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD))
        goto fail;
    if (mappings && load_gamepad_mappings(mappings) < 0)
        fprintf(stderr, "display: gamepad mappings %s: %s\n", mappings, SDL_GetError());
    one_screen = use_one_screen;
    window_scale = scale;
    int width = one_screen ? 1280 : GPU_W * STACKED_SCALE;
    int height = one_screen ? 720 : STACKED_HEIGHT * STACKED_SCALE;
    window = SDL_CreateWindow("FFTA2", width, height,
                              SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY);
    if (!window)
        goto fail;
    if (!one_screen) {
        const float aspect = (float)GPU_W / STACKED_HEIGHT;
        SDL_SetWindowAspectRatio(window, aspect, aspect);
    }
    if (open_compositor(scale, wide_scale) != 0 || !SDL_ClaimWindowForGPUDevice(device, window))
        goto fail;
    window_claimed = 1;
    if (present_metal_open(&presenter, device, SDL_GetGPUSwapchainTextureFormat(device, window),
                           compose_msl, sizeof compose_msl) != 0)
        goto fail;
    if (raster_metal_open(device, scale, wide_scale) != 0)
        goto fail;
    fprintf(stderr, "display: Metal 3D resolution %ux%u (%ux) per DS screen\n",
            GPU_W * scale, GPU_H * scale, scale);
    if (one_screen)
        fprintf(stderr, "display: Metal widescreen resolution %ux%u (%ux)\n",
                raster_wide_width(battle_scale), GPU_H * battle_scale, battle_scale);
    gamepad_refresh(&gamepad);
    next_frame_ns = SDL_GetTicksNS();
    return 0;
fail:
    return display_start_failed(show_alert);
}

static void invalidate_touch_surface(void)
{
    presented.width = 0;
    mouse_touch = (MouseTouch){0};
}

static void touch_at(float wx, float wy)
{
    int width, height, pixels_w, pixels_h;
    if (!SDL_GetWindowSize(window, &width, &height) || width <= 0 || height <= 0 ||
        !SDL_GetWindowSizeInPixels(window, &pixels_w, &pixels_h) ||
        pixels_w != presented.width || pixels_h != presented.height) {
        invalidate_touch_surface();
        arm7_set_touch(0, 0, 0);
        return;
    }
    int x, y;
    if (screen_presentation_touch(&presented, pixels_w, pixels_h,
                                  wx * pixels_w / width, wy * pixels_h / height, &x, &y))
        arm7_set_touch(1, x, y);
    else
        arm7_set_touch(0, 0, 0);
}

/* A mouse position in window points as canvas coordinates; -1 when the
 * window has no size, else whether it is inside the canvas. */
static int window_canvas(float wx, float wy, float *x, float *y)
{
    int width, height, pixels_w, pixels_h;
    if (!SDL_GetWindowSize(window, &width, &height) || !width || !height ||
        !SDL_GetWindowSizeInPixels(window, &pixels_w, &pixels_h))
        return -1;
    return ui_window_to_canvas(ui_fit(pixels_w, pixels_h), wx * pixels_w / width, wy * pixels_h / height, x, y);
}

/* A mouse event over a designed view, in canvas coordinates. */
static void view_pointer(UiEventKind kind, float wx, float wy)
{
    float x, y;
    int inside = window_canvas(wx, wy, &x, &y);
    if (inside < 0 || (!inside && kind == UI_POINTER_DOWN))
        return;
    const UiEvent event = {kind, x, y, 0};
    ui_input_event(&event);
}

static int stage_frame(void)
{
    void *mapped = SDL_MapGPUTransferBuffer(device, upload, true);
    if (!mapped)
        return -1;
    memcpy(mapped, &gpu2d_compose_frame, sizeof gpu2d_compose_frame);
    SDL_UnmapGPUTransferBuffer(device, upload);
    return 0;
}

static void upload_frame(SDL_GPUCommandBuffer *command)
{
    SDL_GPUCopyPass *copy = SDL_BeginGPUCopyPass(command);
    const SDL_GPUTransferBufferLocation src = {.transfer_buffer = upload};
    const SDL_GPUBufferRegion dst = {.buffer = frame_input, .size = sizeof(ComposeFrame)};
    SDL_UploadToGPUBuffer(copy, &src, &dst, true);
    SDL_EndGPUCopyPass(copy);
}

static void compose_frame(SDL_GPUCommandBuffer *command, SDL_GPUTexture *target,
                          SDL_GPUTexture *geometry, ComposeControl control, int wide)
{
    SDL_PushGPUComputeUniformData(command, 0, &control, sizeof control);
    const SDL_GPUStorageTextureReadWriteBinding output = {.texture = target, .cycle = true};
    SDL_GPUComputePass *pass = SDL_BeginGPUComputePass(command, &output, 1, NULL, 0);
    SDL_BindGPUComputePipeline(pass, wide ? wide_compositor : compositor);
    SDL_BindGPUComputeStorageBuffers(pass, 0, &frame_input, 1);
    SDL_BindGPUComputeStorageTextures(pass, 0, &geometry, 1);
    unsigned int width = wide ? raster_wide_width(control.output_scale) : GPU_W * control.output_scale;
    unsigned int height = (wide ? GPU_H : STACKED_HEIGHT) * control.output_scale;
    SDL_DispatchGPUCompute(pass, (width + 7) / 8, height / 8, 1);
    SDL_EndGPUComputePass(pass);
}

static int verify_composition(const unsigned char *expected, ComposeControl control, int tolerance)
{
    if (!readback) {
        const SDL_GPUTransferBufferCreateInfo transfer = {
            .usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, .size = GPU_W * STACKED_HEIGHT * 4,
        };
        readback = SDL_CreateGPUTransferBuffer(device, &transfer);
        if (!readback)
            goto fail;
    }
    if (stage_frame() != 0)
        goto fail;
    SDL_GPUCommandBuffer *command = SDL_AcquireGPUCommandBuffer(device);
    if (!command)
        goto fail;
    upload_frame(command);
    compose_frame(command, screens, raster_metal_texture(1), control, 0);
    SDL_GPUCopyPass *copy = SDL_BeginGPUCopyPass(command);
    const SDL_GPUTextureRegion src = {.texture = screens, .w = GPU_W, .h = STACKED_HEIGHT, .d = 1};
    const SDL_GPUTextureTransferInfo dst = {.transfer_buffer = readback};
    SDL_DownloadFromGPUTexture(copy, &src, &dst);
    SDL_EndGPUCopyPass(copy);
    SDL_GPUFence *fence = SDL_SubmitGPUCommandBufferAndAcquireFence(command);
    if (!fence)
        goto fail;
    bool ready = SDL_WaitForGPUFences(device, true, &fence, 1);
    SDL_ReleaseGPUFence(device, fence);
    if (!ready)
        goto fail;
    const unsigned char *rgba = SDL_MapGPUTransferBuffer(device, readback, false);
    if (!rgba)
        goto fail;
    int mismatch = 0;
    for (int i = 0; i < GPU_W * STACKED_HEIGHT; i++) {
        const unsigned char *a = rgba + i * 4, *b = expected + i * 3;
        mismatch = a[3] != 255;
        for (int channel = 0; channel < 3; channel++) {
            int difference = (int)a[channel] - b[channel];
            mismatch |= difference > tolerance || difference < -tolerance;
        }
        if (mismatch) {
            SDL_SetError("pixel %d,%d: Metal %u,%u,%u,%u CPU %u,%u,%u,255",
                         i % GPU_W, i / GPU_W, a[0], a[1], a[2], a[3], b[0], b[1], b[2]);
            break;
        }
    }
    SDL_UnmapGPUTransferBuffer(device, readback);
    if (!mismatch)
        return 0;
fail:
    fprintf(stderr, "display: GPU verification: %s\n", SDL_GetError());
    return -1;
}

static unsigned int matching_geometry_rows(const RasterInput *input)
{
    unsigned int rows = 0;
    for (int y = 0; input && y < GPU_H; y++) {
        const ComposeLine *line = &gpu2d_compose_frame.scanlines[0][y];
        rows += line->display == COMPOSE_BGOBJ && line->three_d && line->raster_serial == input->serial;
    }
    return rows;
}

int display_verify_picture(const unsigned char *expected)
{
    ComposeControl control = {.power = IO16(0x304), .output_scale = 1};
    if (verify_composition(expected, control, 0) != 0 || raster_metal_verify() != 0)
        return -1;
    const RasterInput *input = gpu3d_raster_input();
    unsigned int rows = matching_geometry_rows(input);
    if (rows) {
        control.raster_scale = 1;
        control.raster_serial = input->serial;
        /* Two RGB666 increments expand to at most nine RGB888 levels. */
        if (verify_composition(expected, control, 9) != 0)
            return -1;
        fprintf(stderr, "display: verified composition with %u Metal 3D scanlines\n", rows);
    }
    return 0;
}

static void compose_battle(SDL_GPUCommandBuffer *command, SDL_GPUTexture *geometry, unsigned int flags)
{
    const ComposeControl control = {
        .power = IO16(0x304), .output_scale = battle_scale,
        .raster_scale = battle_scale, .raster_serial = gpu3d_wide_input()->serial, .flags = flags,
    };
    compose_frame(command, screen_wide, geometry, control, 1);
}

int display_capture_wide(unsigned char *rgb, unsigned int *width, unsigned int *height)
{
    unsigned int w = raster_wide_width(battle_scale), h = GPU_H * battle_scale;
    unsigned int pixels = w * h, bytes = 4 * pixels;
    const RasterInput *input = gpu3d_wide_input();
    unsigned int rows = matching_geometry_rows(input);
    if (!rows) {
        fprintf(stderr, "display: no matching widescreen geometry for the captured frame\n");
        return -1;
    }
    if (raster_metal_stage_wide() != 1 || stage_frame() != 0)
        return -1;
    if (!wide_readback) {
        const SDL_GPUTransferBufferCreateInfo info = {
            .usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, .size = bytes * 2,
        };
        wide_readback = SDL_CreateGPUTransferBuffer(device, &info);
        if (!wide_readback)
            return -1;
    }
    SDL_GPUCommandBuffer *command = SDL_AcquireGPUCommandBuffer(device);
    if (!command)
        return -1;
    upload_frame(command);
    MetalRasterDraws draws = {0};
    SDL_GPUTexture *geometry = raster_metal_draw_wide(command, &draws);
    compose_battle(command, geometry, 0);
    SDL_GPUCopyPass *copy = SDL_BeginGPUCopyPass(command);
    SDL_GPUTextureRegion source = {.texture = screen_wide, .w = w, .h = h, .d = 1};
    SDL_GPUTextureTransferInfo target = {.transfer_buffer = wide_readback};
    SDL_DownloadFromGPUTexture(copy, &source, &target);
    source.texture = geometry;
    target.offset = bytes;
    SDL_DownloadFromGPUTexture(copy, &source, &target);
    SDL_EndGPUCopyPass(copy);
    SDL_GPUFence *fence = SDL_SubmitGPUCommandBufferAndAcquireFence(command);
    if (!fence)
        return -1;
    raster_metal_submitted(&draws);
    bool ready = SDL_WaitForGPUFences(device, true, &fence, 1);
    SDL_ReleaseGPUFence(device, fence);
    if (!ready)
        return -1;
    const unsigned char *rgba = SDL_MapGPUTransferBuffer(device, wide_readback, false);
    if (!rgba)
        return -1;
    const unsigned int *geometry_pixels = (const unsigned int *)(rgba + bytes);
    unsigned int outer_ids[64] = {0};
    unsigned int margin = (w - RASTER_WIDTH * battle_scale) / 2;
    for (unsigned int i = 0; i < pixels; i++) {
        memcpy(rgb + i * 3, rgba + i * 4, 3);
        unsigned int x = i % w;
        unsigned int pixel = geometry_pixels[i];
        if ((x < margin || x >= w - margin) && (pixel & 0x7c0000))
            outer_ids[pixel >> 23 & 63]++;
    }
    SDL_UnmapGPUTransferBuffer(device, wide_readback);
    fprintf(stderr, "wide: %u scanlines, %u extra terrain bounds, %u polygons outside DS (%u alpha textured), outer polygon pixels",
            rows, battle_wide_admitted_tiles(), input->outside, input->outside_textured);
    for (unsigned int id = 0; id < 64; id++)
        if (outer_ids[id])
            fprintf(stderr, " %u=%u", id, outer_ids[id]);
    fputc('\n', stderr);
    *width = w;
    *height = h;
    return 0;
}

/* The one-screen canvas: a 640x360 texture refreshed each presented frame. */
static int stage_canvas(SDL_GPUCommandBuffer *command)
{
    if (!canvas_texture) {
        const SDL_GPUTextureCreateInfo image = {
            .type = SDL_GPU_TEXTURETYPE_2D, .format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM,
            .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER, .width = UI_W, .height = UI_H,
            .layer_count_or_depth = 1, .num_levels = 1,
        };
        const SDL_GPUTransferBufferCreateInfo transfer = {
            .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, .size = sizeof(Canvas),
        };
        canvas_texture = SDL_CreateGPUTexture(device, &image);
        canvas_upload = SDL_CreateGPUTransferBuffer(device, &transfer);
        if (!canvas_texture || !canvas_upload)
            return -1;
    }
    void *mapped = SDL_MapGPUTransferBuffer(device, canvas_upload, true);
    if (!mapped)
        return -1;
    memcpy(mapped, ui_present_canvas(), sizeof(Canvas));
    SDL_UnmapGPUTransferBuffer(device, canvas_upload);
    SDL_GPUCopyPass *copy = SDL_BeginGPUCopyPass(command);
    const SDL_GPUTextureTransferInfo src = {.transfer_buffer = canvas_upload};
    const SDL_GPUTextureRegion dst = {.texture = canvas_texture, .w = UI_W, .h = UI_H, .d = 1};
    SDL_UploadToGPUTexture(copy, &src, &dst, true);
    SDL_EndGPUCopyPass(copy);
    return 0;
}

static SDL_FColor ui_color(unsigned int rgba)
{
    return (SDL_FColor){(rgba & 255) / 255.0f, ((rgba >> 8) & 255) / 255.0f, ((rgba >> 16) & 255) / 255.0f, 1};
}

/* A designed one-screen view: the widened 3D room (if the view wants it and
 * this frame has it), then the canvas, both in the integer-scaled area. */
static void present_view(const MetalPresenter *presenter, SDL_GPUCommandBuffer *command, SDL_GPUTexture *target,
                         Uint32 width, Uint32 height, int wide)
{
    UiFit fit = ui_fit((int)width, (int)height);
    ViewRect area = {fit.area.x, fit.area.y, fit.area.w, fit.area.h};
    SDL_FColor backdrop = ui_color(ui_view_frame()->backdrop);
    SDL_GPULoadOp load = SDL_GPU_LOADOP_CLEAR;
    if (wide) {
        /* Clear the margins to the backdrop, then the room fills the area. */
        const SDL_GPUColorTargetInfo clear = {
            .texture = target, .clear_color = backdrop, .load_op = SDL_GPU_LOADOP_CLEAR,
            .store_op = SDL_GPU_STOREOP_STORE,
        };
        SDL_EndGPURenderPass(SDL_BeginGPURenderPass(command, &clear, 1, NULL));
        const ViewRect source = {0, 0, (int)raster_wide_width(battle_scale), GPU_H * (int)battle_scale};
        present_metal_panel(presenter, command, screen_wide, source, target, area, SDL_GPU_LOADOP_LOAD);
        load = SDL_GPU_LOADOP_LOAD;
    }
    if (stage_canvas(command) != 0)
        return;
    if (load == SDL_GPU_LOADOP_CLEAR) {
        const SDL_GPUColorTargetInfo clear = {
            .texture = target, .clear_color = backdrop, .load_op = SDL_GPU_LOADOP_CLEAR,
            .store_op = SDL_GPU_STOREOP_STORE,
        };
        SDL_EndGPURenderPass(SDL_BeginGPURenderPass(command, &clear, 1, NULL));
    }
    present_metal_canvas(presenter, command, canvas_texture, target, area, SDL_GPU_LOADOP_LOAD, backdrop);
}

/* --present-shot: the designed view as the window would show it at WIDTH x
 * HEIGHT, without a window. */
static void update_layout(int one);
typedef struct { int wide, raster_ready; } FramePlan;
static int plan_frame(FramePlan *plan);
static void render_frame(const MetalPresenter *p, SDL_GPUCommandBuffer *command, SDL_GPUTexture *target,
                         Uint32 width, Uint32 height, const FramePlan *plan, MetalRasterDraws *draws,
                         ScreenPresentation *shown);

/* --present-shot: the frame as the window would show it at WIDTH x HEIGHT,
 * designed view or stock layout, without a window. */
int display_capture_view(unsigned char *rgb, unsigned int width, unsigned int height)
{
    static SDL_GPUTexture *view_target;
    static SDL_GPUTransferBuffer *view_readback;
    static MetalPresenter capture;
    static unsigned int target_w, target_h;
    if (!window_scale)
        window_scale = 1;
    update_layout(1); /* captures are of the one-screen modes */
    if (!capture.pipeline && present_metal_open(&capture, device, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM,
                                                compose_msl, sizeof compose_msl) != 0)
        return -1;
    if (!view_target || target_w != width || target_h != height) {
        if (view_target) SDL_ReleaseGPUTexture(device, view_target);
        if (view_readback) SDL_ReleaseGPUTransferBuffer(device, view_readback);
        const SDL_GPUTextureCreateInfo image = {
            .type = SDL_GPU_TEXTURETYPE_2D, .format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM,
            .usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER,
            .width = width, .height = height, .layer_count_or_depth = 1, .num_levels = 1,
        };
        const SDL_GPUTransferBufferCreateInfo info = {
            .usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, .size = width * height * 4,
        };
        view_target = SDL_CreateGPUTexture(device, &image);
        view_readback = SDL_CreateGPUTransferBuffer(device, &info);
        if (!view_target || !view_readback)
            return -1;
        target_w = width;
        target_h = height;
    }
    FramePlan plan;
    if (plan_frame(&plan) != 0)
        return -1;
    SDL_GPUCommandBuffer *command = SDL_AcquireGPUCommandBuffer(device);
    if (!command)
        return -1;
    MetalRasterDraws draws = {0};
    render_frame(&capture, command, view_target, width, height, &plan, &draws, NULL);
    SDL_GPUCopyPass *copy = SDL_BeginGPUCopyPass(command);
    const SDL_GPUTextureRegion source = {.texture = view_target, .w = width, .h = height, .d = 1};
    const SDL_GPUTextureTransferInfo destination = {.transfer_buffer = view_readback};
    SDL_DownloadFromGPUTexture(copy, &source, &destination);
    SDL_EndGPUCopyPass(copy);
    SDL_GPUFence *fence = SDL_SubmitGPUCommandBufferAndAcquireFence(command);
    if (!fence)
        return -1;
    raster_metal_submitted(&draws);
    bool ready = SDL_WaitForGPUFences(device, true, &fence, 1);
    SDL_ReleaseGPUFence(device, fence);
    if (!ready)
        return -1;
    const unsigned char *rgba = SDL_MapGPUTransferBuffer(device, view_readback, false);
    if (!rgba)
        return -1;
    for (unsigned int i = 0; i < width * height; i++)
        memcpy(rgb + i * 3, rgba + i * 4, 3);
    SDL_UnmapGPUTransferBuffer(device, view_readback);
    return 0;
}

/* The frame for TARGET (WIDTH x HEIGHT): a designed one-screen view, or the
 * stock layout. Shared by the window and by --present-shot captures. */

static int plan_frame(FramePlan *plan)
{
    if (stage_frame() != 0)
        return -1;
    int view = ui_presenting();
    plan->wide = view ? ui_wide_list_wanted() && battle_wide_active() && matching_geometry_rows(gpu3d_wide_input())
                      : current_layout.kind == LAYOUT_BATTLE_WIDE;
    plan->raster_ready = plan->wide ? raster_metal_stage_wide() : raster_metal_stage(window_scale);
    return plan->raster_ready < 0 ? -1 : 0;
}

/* SHOWN gets the DS panels' placement for touch (screen_presentation_make);
 * a designed view takes the pointer itself, so it gets none (width 0). */
static void render_frame(const MetalPresenter *p, SDL_GPUCommandBuffer *command, SDL_GPUTexture *target,
                         Uint32 width, Uint32 height, const FramePlan *plan, MetalRasterDraws *draws,
                         ScreenPresentation *shown)
{
    if (shown)
        *shown = (ScreenPresentation){0};
    int view = ui_presenting(), wide = plan->wide, raster_ready = plan->raster_ready;
    upload_frame(command);
    SDL_GPUTexture *geometry = raster_ready && !wide ? raster_metal_draw(command, window_scale, draws) :
        raster_metal_texture(window_scale);
    const RasterInput *input = raster_ready ? gpu3d_raster_input() : NULL;
    const ComposeControl control = {
        .power = IO16(0x304), .output_scale = window_scale,
        .raster_scale = raster_ready && !wide ? window_scale : 0, .raster_serial = input ? input->serial : 0,
    };
    compose_frame(command, window_screens, geometry, control, 0);
    if (wide)
        compose_battle(command, raster_metal_draw_wide(command, draws), !view ? 0 : ui_wide_keeps_2d() ? 0 : COMPOSE_WIDE_3D_ONLY);
    if (view) {
        present_view(p, command, target, width, height, wide);
        return;
    }
    ScreenPresentation frame = screen_presentation_make(&current_layout, width, height, battle_scale);
    SDL_GPULoadOp load = SDL_GPU_LOADOP_CLEAR;
    for (int screen = 0; screen < 2; screen++) {
        ViewRect rect = screen_layout_panel(&frame.layout, frame.area, screen);
        if (!rect.w || !rect.h)
            continue;
        int wide_main = wide && current_layout.screen[screen].w == RASTER_WIDE_WIDTH;
        ViewRect source = {
            .y = wide_main ? 0 : screen * GPU_H * window_scale,
            .w = wide_main ? raster_wide_width(battle_scale) : GPU_W * window_scale,
            .h = GPU_H * (wide_main ? battle_scale : window_scale),
        };
        present_metal_panel(p, command, wide_main ? screen_wide : window_screens, source, target, rect, load);
        load = SDL_GPU_LOADOP_LOAD;
    }
    if (load == SDL_GPU_LOADOP_CLEAR) {
        /* A tiny drawable can round both panel rectangles down to zero. */
        const SDL_GPUColorTargetInfo clear = {
            .texture = target, .clear_color = {.a = 1},
            .load_op = SDL_GPU_LOADOP_CLEAR, .store_op = SDL_GPU_STOREOP_STORE,
        };
        SDL_EndGPURenderPass(SDL_BeginGPURenderPass(command, &clear, 1, NULL));
    }
    if (shown)
        *shown = frame;
}

static int present(void)
{
    if (SDL_GetWindowFlags(window) & (SDL_WINDOW_HIDDEN | SDL_WINDOW_MINIMIZED)) {
        invalidate_touch_surface();
        return 0;
    }
    FramePlan plan;
    if (plan_frame(&plan) != 0)
        return -1;
    SDL_GPUCommandBuffer *command = SDL_AcquireGPUCommandBuffer(device);
    if (!command)
        return -1;
    SDL_GPUTexture *target;
    Uint32 width, height;
    if (!SDL_WaitAndAcquireGPUSwapchainTexture(command, window, &target, &width, &height)) {
        fprintf(stderr, "display: acquire swapchain: %s\n", SDL_GetError());
        SDL_CancelGPUCommandBuffer(command);
        return -1;
    }
    if (!target) {
        invalidate_touch_surface();
        SDL_CancelGPUCommandBuffer(command);
        return 0;
    }
    MetalRasterDraws draws = {0};
    ScreenPresentation frame;
    render_frame(&presenter, command, target, width, height, &plan, &draws, &frame);
    if (!SDL_SubmitGPUCommandBuffer(command))
        return -1;
    raster_metal_submitted(&draws);
    mouse_touch_present(&mouse_touch, &presented, &frame);
    return 0;
}

void display_set_gameplay_settings(AppSettings *settings, GameplayOverrides cli)
{
    app_settings = settings;
    gameplay_cli = cli;
}

static int settings_hotkey(const SDL_KeyboardEvent *key)
{
    return !key->repeat && (key->key == SDLK_F1 || (key->key == SDLK_COMMA && (key->mod & SDL_KMOD_GUI)));
}

static bool display_accepts_event(const SDL_Event *event, SDL_WindowID window_id)
{
    if (event->type >= SDL_EVENT_WINDOW_FIRST && event->type <= SDL_EVENT_WINDOW_LAST)
        return event->window.windowID == window_id;
    switch (event->type) {
    case SDL_EVENT_KEY_DOWN:
    case SDL_EVENT_KEY_UP:
        return event->key.windowID == window_id;
    case SDL_EVENT_MOUSE_MOTION:
        return event->motion.windowID == window_id;
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
    case SDL_EVENT_MOUSE_BUTTON_UP:
        return event->button.windowID == window_id;
    default:
        return true;
    }
}

static int run_gameplay_options(int fast_forward)
{
    if (gameplay_overlay_open(window, app_settings, gameplay_cli))
        return 0;
    audio_set_fast_forward(1);
    int quit = 0;
    const SDL_WindowID window_id = SDL_GetWindowID(window);
    while (!quit && !gameplay_overlay_should_close()) {
        (void)gamepad_buttons(&gamepad, false);
        SDL_Event event;
        if (!SDL_WaitEventTimeout(&event, 33) || !display_accepts_event(&event, window_id))
            continue;
        quit = event.type == SDL_EVENT_QUIT || event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED;
        if (event.type == SDL_EVENT_KEY_DOWN &&
            (event.key.key == SDLK_ESCAPE || settings_hotkey(&event.key)))
            break;
        if (event.type == SDL_EVENT_GAMEPAD_ADDED || event.type == SDL_EVENT_GAMEPAD_REMOVED)
            gamepad_refresh(&gamepad);
        if (event.type == SDL_EVENT_AUDIO_DEVICE_REMOVED)
            audio_device_removed(event.adevice.which);
    }
    gameplay_overlay_close();
    audio_set_fast_forward(fast_forward);
    SDL_FlushEvents(SDL_EVENT_KEY_DOWN, SDL_EVENT_KEY_UP);
    SDL_FlushEvents(SDL_EVENT_MOUSE_BUTTON_DOWN, SDL_EVENT_MOUSE_BUTTON_UP);
    next_frame_ns = SDL_GetTicksNS();
    return quit ? -1 : 0;
}

/* The in-kit settings screen (port/ui/settings.c) in --screens wide, in
 * place of the AppKit panel and paused the same way: the game does not
 * step while this loop runs, sound is held, held keys are released, and
 * on closing input events are flushed and the gamepad buttons still held
 * are ignored until released. Only the canvas is presented (the paused
 * view's canvas dimmed behind the screen), so no 3D is re-rendered. */
static int settings_save(void *context, unsigned id, int enabled)
{
    return app_save_gameplay_option(context, id, enabled);
}

static int present_settings(void)
{
    ui_settings_refresh();
    SDL_GPUCommandBuffer *command = SDL_AcquireGPUCommandBuffer(device);
    if (!command)
        return -1;
    SDL_GPUTexture *target = NULL;
    Uint32 width, height;
    if (!SDL_WaitAndAcquireGPUSwapchainTexture(command, window, &target, &width, &height) || !target) {
        SDL_CancelGPUCommandBuffer(command);
        return target ? -1 : 0;
    }
    present_view(&presenter, command, target, width, height, 0);
    return SDL_SubmitGPUCommandBuffer(command) ? 0 : -1;
}

/* One window event for the settings screen; 1 to quit the app. */
static int settings_event(const SDL_Event *event)
{
    float x, y;
    switch (event->type) {
    case SDL_EVENT_QUIT:
    case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
        return 1;
    case SDL_EVENT_KEY_DOWN: {
        unsigned int bit = keyboard_button(event->key.key);
        if (event->key.key == SDLK_ESCAPE || settings_hotkey(&event->key))
            settings_input(&(UiEvent){UI_KEYS, 0, 0, 1u << 1}); /* as B */
        else if (!event->key.repeat || (bit & 0xf0)) { /* only the D-pad repeats */
            ui_set_device(UI_DEVICE_KEYBOARD);
            settings_input(&(UiEvent){UI_KEYS, 0, 0, bit});
        }
        break;
    }
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
        gamepad_used(event->gbutton.which);
        settings_input(&(UiEvent){UI_KEYS, 0, 0, gamepad_button_bit((SDL_GamepadButton)event->gbutton.button)});
        break;
    case SDL_EVENT_GAMEPAD_ADDED:
    case SDL_EVENT_GAMEPAD_REMOVED:
        gamepad_refresh(&gamepad);
        break;
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
    case SDL_EVENT_MOUSE_BUTTON_UP:
        if (event->button.button == SDL_BUTTON_LEFT && window_canvas(event->button.x, event->button.y, &x, &y) > 0)
            settings_input(&(UiEvent){event->type == SDL_EVENT_MOUSE_BUTTON_DOWN ? UI_POINTER_DOWN : UI_POINTER_UP,
                                      x, y, 0});
        break;
    case SDL_EVENT_MOUSE_MOTION:
        if (window_canvas(event->motion.x, event->motion.y, &x, &y) > 0)
            settings_input(&(UiEvent){UI_POINTER_MOVE, x, y, 0});
        break;
    }
    return 0;
}

static int run_settings_screen(int fast_forward)
{
    app_load_gameplay_settings(app_settings);
    const SettingsStore store = {app_settings->gameplay, gameplay_cli, settings_save, app_settings};
    settings_open(&store);
    audio_set_fast_forward(1);
    int quit = 0;
    while (!quit && !settings_should_close()) {
        if (present_settings() != 0)
            fprintf(stderr, "display: settings: %s\n", SDL_GetError());
        SDL_Event event;
        if (!SDL_WaitEventTimeout(&event, 33))
            continue;
        /* every queued event before the next present (each present waits
         * for the display) */
        do
            quit |= settings_event(&event);
        while (!quit && !settings_should_close() && SDL_PollEvent(&event));
    }
    settings_close();
    audio_set_fast_forward(fast_forward);
    SDL_FlushEvents(SDL_EVENT_KEY_DOWN, SDL_EVENT_KEY_UP);
    SDL_FlushEvents(SDL_EVENT_MOUSE_BUTTON_DOWN, SDL_EVENT_MOUSE_BUTTON_UP);
    next_frame_ns = SDL_GetTicksNS();
    return quit ? -1 : 0;
}

static void update_layout(int one)
{
    current_layout = screen_layout_current(one);
    if (one && battle_wide_active() && matching_geometry_rows(gpu3d_wide_input()))
        current_layout = screen_layout_make(LAYOUT_BATTLE_WIDE, gpu2d_top_engine() != 0);
}

int display_frame(int interactive, int fast_forward)
{
    update_layout(one_screen);
    const SDL_WindowID window_id = SDL_GetWindowID(window);
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        if (!display_accepts_event(&ev, window_id))
            continue;
        if (ev.type == SDL_EVENT_QUIT || ev.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED ||
            (ev.type == SDL_EVENT_KEY_DOWN && !ev.key.repeat && ev.key.key == SDLK_ESCAPE))
            return -1;
        if (ev.type == SDL_EVENT_AUDIO_DEVICE_REMOVED)
            audio_device_removed(ev.adevice.which);
        if (!interactive)
            continue;
        if (app_settings && ev.type == SDL_EVENT_KEY_DOWN && settings_hotkey(&ev.key)) {
            mouse_touch = (MouseTouch){0};
            keyboard = (KeyboardInput){0};
            io_set_keys(0);
            arm7_set_xy(0);
            arm7_set_touch(0, 0, 0);
            int result = one_screen == 2 && ui_kit_ready() ? run_settings_screen(fast_forward)
                                                           : run_gameplay_options(fast_forward);
            gamepad_suspend(&gamepad);
            return result;
        }
        switch (ev.type) {
        case SDL_EVENT_KEY_DOWN:
            ui_set_device(UI_DEVICE_KEYBOARD);
            /* fall through */
        case SDL_EVENT_KEY_UP:
            keyboard_handle_event(&keyboard, &ev.key);
            break;
        case SDL_EVENT_GAMEPAD_ADDED:
        case SDL_EVENT_GAMEPAD_REMOVED:
            gamepad_refresh(&gamepad);
            break;
        case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
        case SDL_EVENT_GAMEPAD_BUTTON_UP:
            if (ev.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN)
                gamepad_used(ev.gbutton.which); /* the hint glyphs follow the device */
            gamepad_handle_button(&gamepad, &ev.gbutton);
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_MOTION:
        case SDL_EVENT_MOUSE_BUTTON_UP:
            /* a designed view takes the pointer; the DS's touch otherwise */
            if (ui_active_view()) {
                if (ev.type == SDL_EVENT_MOUSE_MOTION)
                    view_pointer(UI_POINTER_MOVE, ev.motion.x, ev.motion.y);
                else if (ev.button.button == SDL_BUTTON_LEFT)
                    view_pointer(ev.type == SDL_EVENT_MOUSE_BUTTON_DOWN ? UI_POINTER_DOWN : UI_POINTER_UP,
                                 ev.button.x, ev.button.y);
                break;
            }
            if (presented.width > 0)
                mouse_touch_event(&mouse_touch, &ev);
            break;
        case SDL_EVENT_WINDOW_FOCUS_LOST:
            keyboard = (KeyboardInput){0};
            mouse_touch = (MouseTouch){0};
            gamepad_suspend(&gamepad);
            break;
        case SDL_EVENT_WINDOW_HIDDEN:
        case SDL_EVENT_WINDOW_MINIMIZED:
        case SDL_EVENT_WINDOW_RESIZED:
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
        case SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED:
            invalidate_touch_surface();
            break;
        }
    }
    if (interactive) {
        bool focused = SDL_GetKeyboardFocus() == window;
        if (!focused) {
            keyboard = (KeyboardInput){0};
            mouse_touch = (MouseTouch){0};
        }
        float x, y;
        int touching = 0;
        if (mouse_touch_sample(&mouse_touch, &x, &y)) {
            touch_at(x, y);
            touching = 1;
        } else {
            arm7_set_touch(0, 0, 0);
        }
        unsigned int buttons = keyboard_sample(&keyboard) | gamepad_buttons(&gamepad, focused);
        UiInjection injection = ui_input_take(ui_scene()->sub);
        if (injection.active) {
            buttons |= injection.keys;
            if (!touching)
                arm7_set_touch(injection.touching, injection.x, injection.y);
        }
        io_set_keys(buttons & 0x3ff);
        arm7_set_xy(buttons >> 10);
    }

    if (fast_forward != fast_forwarding) {
        fast_forwarding = fast_forward;
        frames_since_present = 0;
        next_frame_ns = SDL_GetTicksNS();
    }
    /* Keep polling input every game frame. Present one in three while fast-forwarding. */
    if (fast_forward && ++frames_since_present < 3)
        return 0;
    frames_since_present = 0;

    if (present() < 0) {
        fprintf(stderr, "display: present: %s\n", SDL_GetError());
        return -2;
    }

    /* the DS's frame: 263 lines of 2130 cycles at 33.513982 MHz */
    next_frame_ns += (Uint64)(1e9 * 263 * 2130 / 33513982.0);
    Uint64 now = SDL_GetTicksNS();
    if (next_frame_ns > now)
        SDL_DelayPrecise(next_frame_ns - now);
    else if (now - next_frame_ns > 100000000ull)
        next_frame_ns = now; /* far behind (a debugger stop): start pacing afresh */
    return 0;
}

void display_close(void)
{
    gameplay_overlay_close();
    raster_metal_close();
    gamepad_close(&gamepad);
    if (upload) SDL_ReleaseGPUTransferBuffer(device, upload);
    if (readback) SDL_ReleaseGPUTransferBuffer(device, readback);
    if (frame_input) SDL_ReleaseGPUBuffer(device, frame_input);
    if (screens) SDL_ReleaseGPUTexture(device, screens);
    if (window_screens) SDL_ReleaseGPUTexture(device, window_screens);
    if (screen_wide) SDL_ReleaseGPUTexture(device, screen_wide);
    if (canvas_texture) SDL_ReleaseGPUTexture(device, canvas_texture);
    if (canvas_upload) SDL_ReleaseGPUTransferBuffer(device, canvas_upload);
    if (wide_compositor) SDL_ReleaseGPUComputePipeline(device, wide_compositor);
    if (wide_readback) SDL_ReleaseGPUTransferBuffer(device, wide_readback);
    if (compositor) SDL_ReleaseGPUComputePipeline(device, compositor);
    present_metal_close(&presenter, device);
    if (window_claimed) SDL_ReleaseWindowFromGPUDevice(device, window);
    if (device) SDL_DestroyGPUDevice(device);
    if (window) SDL_DestroyWindow(window);
    if (display_subsystems)
        SDL_QuitSubSystem(display_subsystems);

    display_subsystems = 0;
    window = NULL;
    device = NULL;
    window_claimed = 0;
    screens = window_screens = screen_wide = NULL;
    compositor = wide_compositor = NULL;
    frame_input = NULL;
    upload = readback = wide_readback = NULL;
    app_settings = NULL;
    keyboard = (KeyboardInput){0};
    invalidate_touch_surface();
    fast_forwarding = 0;
    frames_since_present = 0;
}
