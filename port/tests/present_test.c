/* Exercise panel scaling with a two-by-two image inside a guard border. */
#include <SDL3/SDL.h>
#include <stdio.h>

#include "compose_msl.h"
#include "present_metal.h"

enum { WIDTH = 12, HEIGHT = 6, SOURCE_SIZE = 4 };
static const SDL_GPUTextureFormat format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
static const ViewRect source = {1, 1, 2, 2};
static const ViewRect fractional = {1, 1, 3, 3};
static const ViewRect integer = {5, 1, 4, 4};
static const ViewRect reduced = {10, 1, 1, 1};

static SDL_GPUTexture *texture(SDL_GPUDevice *device, unsigned int width, unsigned int height,
                               SDL_GPUTextureUsageFlags usage)
{
    const SDL_GPUTextureCreateInfo info = {
        .type = SDL_GPU_TEXTURETYPE_2D, .format = format, .usage = usage,
        .width = width, .height = height, .layer_count_or_depth = 1, .num_levels = 1,
    };
    return SDL_CreateGPUTexture(device, &info);
}

static int channel_near(Uint8 actual, int expected)
{
    return actual == expected || (expected == 128 && actual == 127);
}

static int check_rect(const Uint8 *pixels, ViewRect rect, const int *levels)
{
    for (int y = 0; y < rect.h; y++) {
        for (int x = 0; x < rect.w; x++) {
            const Uint8 *rgba = pixels + 4 * ((rect.y + y) * WIDTH + rect.x + x);
            if (!channel_near(rgba[0], levels[x]) || !channel_near(rgba[1], levels[y]) ||
                rgba[2] != 0 || rgba[3] != 255)
                return 0;
        }
    }
    return 1;
}

static int contains(ViewRect rect, int x, int y)
{
    return x >= rect.x && x < rect.x + rect.w && y >= rect.y && y < rect.y + rect.h;
}

static int check_letterbox(const Uint8 *pixels)
{
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (contains(fractional, x, y) || contains(integer, x, y) || contains(reduced, x, y))
                continue;
            const Uint8 *rgba = pixels + 4 * (y * WIDTH + x);
            if (rgba[0] || rgba[1] || rgba[2] || rgba[3] != 255)
                return 0;
        }
    }
    return 1;
}

static int check_presentation(SDL_GPUDevice *device, const MetalPresenter *presenter)
{
    SDL_GPUTexture *input = texture(device, SOURCE_SIZE, SOURCE_SIZE, SDL_GPU_TEXTUREUSAGE_SAMPLER);
    SDL_GPUTexture *output = texture(device, WIDTH, HEIGHT, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET);
    const SDL_GPUTransferBufferCreateInfo upload_info = {
        .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, .size = SOURCE_SIZE * SOURCE_SIZE * 4,
    };
    const SDL_GPUTransferBufferCreateInfo download_info = {
        .usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, .size = WIDTH * HEIGHT * 4,
    };
    SDL_GPUTransferBuffer *upload = SDL_CreateGPUTransferBuffer(device, &upload_info);
    SDL_GPUTransferBuffer *download = SDL_CreateGPUTransferBuffer(device, &download_info);
    if (!input || !output || !upload || !download)
        return 2;
    Uint8 *mapped = SDL_MapGPUTransferBuffer(device, upload, false);
    if (!mapped)
        return 2;
    for (int y = 0; y < SOURCE_SIZE; y++) {
        for (int x = 0; x < SOURCE_SIZE; x++) {
            Uint8 *rgba = mapped + 4 * (y * SOURCE_SIZE + x);
            int inside = x >= 1 && x <= 2 && y >= 1 && y <= 2;
            rgba[0] = !inside || x == 2 ? 255 : 0;
            rgba[1] = inside && y == 2 ? 255 : 0;
            rgba[2] = inside ? 0 : 255;
            rgba[3] = 255;
        }
    }
    SDL_UnmapGPUTransferBuffer(device, upload);
    SDL_GPUCommandBuffer *command = SDL_AcquireGPUCommandBuffer(device);
    if (!command)
        return 2;
    SDL_GPUCopyPass *copy = SDL_BeginGPUCopyPass(command);
    const SDL_GPUTextureTransferInfo upload_source = {.transfer_buffer = upload};
    const SDL_GPUTextureRegion input_region = {
        .texture = input, .w = SOURCE_SIZE, .h = SOURCE_SIZE, .d = 1,
    };
    SDL_UploadToGPUTexture(copy, &upload_source, &input_region, false);
    SDL_EndGPUCopyPass(copy);
    present_metal_panel(presenter, command, input, source, output, fractional, SDL_GPU_LOADOP_CLEAR);
    present_metal_panel(presenter, command, input, source, output, integer, SDL_GPU_LOADOP_LOAD);
    present_metal_panel(presenter, command, input, source, output, reduced, SDL_GPU_LOADOP_LOAD);
    copy = SDL_BeginGPUCopyPass(command);
    const SDL_GPUTextureRegion output_region = {.texture = output, .w = WIDTH, .h = HEIGHT, .d = 1};
    const SDL_GPUTextureTransferInfo download_target = {.transfer_buffer = download};
    SDL_DownloadFromGPUTexture(copy, &output_region, &download_target);
    SDL_EndGPUCopyPass(copy);
    SDL_GPUFence *fence = SDL_SubmitGPUCommandBufferAndAcquireFence(command);
    if (!fence || !SDL_WaitForGPUFences(device, true, &fence, 1))
        return 2;
    SDL_ReleaseGPUFence(device, fence);
    const Uint8 *pixels = SDL_MapGPUTransferBuffer(device, download, false);
    if (!pixels)
        return 2;
    int exact = check_rect(pixels, integer, (int[]){0, 0, 255, 255});
    int smooth = check_rect(pixels, fractional, (int[]){0, 128, 255});
    int downsampled = check_rect(pixels, reduced, (int[]){128});
    int letterbox = check_letterbox(pixels);
    SDL_UnmapGPUTransferBuffer(device, download);
    SDL_ReleaseGPUTransferBuffer(device, download);
    SDL_ReleaseGPUTransferBuffer(device, upload);
    SDL_ReleaseGPUTexture(device, output);
    SDL_ReleaseGPUTexture(device, input);
    printf("Integer scale keeps source colors: %s\n", exact ? "pass" : "FAIL");
    printf("Fractional scale blends covered pixels inside the panel: %s\n", smooth ? "pass" : "FAIL");
    printf("Downscaling averages the pixel footprint: %s\n", downsampled ? "pass" : "FAIL");
    printf("Letterbox stays black: %s\n", letterbox ? "pass" : "FAIL");
    return !(exact && smooth && downsampled && letterbox);
}

int main(void)
{
    if (!SDL_Init(SDL_INIT_VIDEO))
        return 2;
    SDL_GPUDevice *device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_MSL, false, "metal");
    MetalPresenter presenter = {0};
    int result = 2;
    if (device && present_metal_open(&presenter, device, format, compose_msl, sizeof compose_msl) == 0)
        result = check_presentation(device, &presenter);
    if (result == 2)
        fprintf(stderr, "Metal presentation test: %s\n", SDL_GetError());
    if (device) {
        present_metal_close(&presenter, device);
        SDL_DestroyGPUDevice(device);
    }
    SDL_Quit();
    return result;
}
