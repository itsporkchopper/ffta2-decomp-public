#include "raster_metal.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "gpu3d.h"
#include "raster_msl.h"

static SDL_GPUDevice *device;
static SDL_GPUComputePipeline *rasterize, *resolve, *rasterize_resolved;
static SDL_GPUBuffer *scene_buffer, *tiles_buffer, *sample_buffer;
static SDL_GPUTransferBuffer *scene_upload, *tiles_upload, *readback;
static SDL_GPUTexture *results[RASTER_MAX_SCALE], *wide;
static RasterTarget wide_target;
static MetalRasterDraws cached;
static const RasterInput *staged_input;
static unsigned int staged_serial;
static bool staged_edge_marking;
static Uint32 scene_bytes, tiles_bytes, sample_bytes;

_Static_assert(sizeof(RasterVertex) == 36 && sizeof(RasterPolygon) == 420, "Metal polygon layout");
_Static_assert(sizeof(RasterPrimitive) == 804, "Metal primitive layout");
_Static_assert(sizeof(RasterRegisters) == 140 && sizeof(RasterSample) == 16, "Metal raster layout");

static SDL_GPUComputePipeline *kernel(const char *entry, unsigned int inputs, unsigned int buffers,
                                      unsigned int textures)
{
    const SDL_GPUComputePipelineCreateInfo info = {
        .code = raster_msl, .code_size = sizeof raster_msl, .entrypoint = entry,
        .format = SDL_GPU_SHADERFORMAT_MSL, .num_uniform_buffers = 1,
        .num_readonly_storage_buffers = inputs, .num_readwrite_storage_buffers = buffers,
        .num_readwrite_storage_textures = textures, .threadcount_x = 8, .threadcount_y = 8, .threadcount_z = 1,
    };
    return SDL_CreateGPUComputePipeline(device, &info);
}

static SDL_GPUBuffer *buffer(Uint32 size, SDL_GPUBufferUsageFlags usage)
{
    const SDL_GPUBufferCreateInfo info = {.size = size, .usage = usage};
    return SDL_CreateGPUBuffer(device, &info);
}

static SDL_GPUTransferBuffer *transfer(Uint32 size, SDL_GPUTransferBufferUsage usage)
{
    const SDL_GPUTransferBufferCreateInfo info = {.size = size, .usage = usage};
    return SDL_CreateGPUTransferBuffer(device, &info);
}

static SDL_GPUTexture *raster_output(unsigned int width, unsigned int height)
{
    const SDL_GPUTextureCreateInfo info = {
        .type = SDL_GPU_TEXTURETYPE_2D, .format = SDL_GPU_TEXTUREFORMAT_R32_UINT,
        .usage = SDL_GPU_TEXTUREUSAGE_COMPUTE_STORAGE_READ | SDL_GPU_TEXTUREUSAGE_COMPUTE_STORAGE_WRITE,
        .width = width, .height = height, .layer_count_or_depth = 1, .num_levels = 1,
    };
    return SDL_CreateGPUTexture(device, &info);
}

int raster_metal_open(SDL_GPUDevice *gpu, unsigned int scale, unsigned int wide_scale)
{
    if (scale < 1 || scale > RASTER_MAX_SCALE) {
        SDL_SetError("Invalid raster scale %u", scale);
        return -1;
    }
    if (wide_scale < 1 || wide_scale > RASTER_MAX_SCALE) {
        SDL_SetError("Invalid widescreen raster scale %u", wide_scale);
        return -1;
    }
    if (device)
        return 0;
    device = gpu;
    wide_target = (RasterTarget){wide_scale, raster_wide_width(wide_scale),
                                 RASTER_WIDE_TILE_COLS, raster_wide_crop(wide_scale)};
    unsigned int wide_height = RASTER_HEIGHT * wide_scale;
    rasterize = kernel("raster_picture", 2, 1, 0);
    if (!rasterize)
        goto fail;
    resolve = kernel("resolve_picture", 2, 0, 1);
    if (!resolve)
        goto fail;
    rasterize_resolved = kernel("raster_resolved_picture", 2, 0, 1);
    if (!rasterize_resolved)
        goto fail;
    scene_buffer = buffer(sizeof(RasterScene), SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_READ);
    tiles_buffer = buffer(sizeof(RasterTiles), SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_READ);
    unsigned int samples = SDL_max(RASTER_WIDTH * RASTER_HEIGHT * scale * scale,
                                   wide_target.width * wide_height);
    sample_bytes = sizeof(RasterSample) * 2 * samples;
    scene_upload = transfer(sizeof(RasterScene), SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD);
    tiles_upload = transfer(sizeof(RasterTiles), SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD);
    if (!scene_buffer || !tiles_buffer || !scene_upload || !tiles_upload)
        goto fail;
    results[0] = raster_output(RASTER_WIDTH, RASTER_HEIGHT);
    if (scale > 1)
        results[scale - 1] = raster_output(RASTER_WIDTH * scale, RASTER_HEIGHT * scale);
    wide = raster_output(wide_target.width, wide_height);
    if (!results[0] || !results[scale - 1] || !wide)
        goto fail;
    gpu3d_record_raster(1);
    gpu3d_set_wide_scale(wide_scale);
    return 0;
fail:
    fprintf(stderr, "display: Metal rasterizer: %s\n", SDL_GetError());
    raster_metal_close();
    return -1;
}

void raster_metal_close(void)
{
    if (!device)
        return;
    if (rasterize) SDL_ReleaseGPUComputePipeline(device, rasterize);
    if (resolve) SDL_ReleaseGPUComputePipeline(device, resolve);
    if (rasterize_resolved) SDL_ReleaseGPUComputePipeline(device, rasterize_resolved);
    if (scene_buffer) SDL_ReleaseGPUBuffer(device, scene_buffer);
    if (tiles_buffer) SDL_ReleaseGPUBuffer(device, tiles_buffer);
    if (sample_buffer) SDL_ReleaseGPUBuffer(device, sample_buffer);
    if (scene_upload) SDL_ReleaseGPUTransferBuffer(device, scene_upload);
    if (tiles_upload) SDL_ReleaseGPUTransferBuffer(device, tiles_upload);
    if (readback) SDL_ReleaseGPUTransferBuffer(device, readback);
    for (unsigned int i = 0; i < RASTER_MAX_SCALE; i++)
        if (results[i]) SDL_ReleaseGPUTexture(device, results[i]);
    if (wide) SDL_ReleaseGPUTexture(device, wide);
    wide = NULL;
    rasterize = resolve = rasterize_resolved = NULL;
    scene_buffer = tiles_buffer = sample_buffer = NULL;
    scene_upload = tiles_upload = readback = NULL;
    memset(results, 0, sizeof results);
    cached = (MetalRasterDraws){0};
    staged_input = NULL;
    staged_serial = 0;
    staged_edge_marking = false;
    gpu3d_record_raster(0);
    gpu3d_set_wide_scale(RASTER_WIDE_SCALE);
    device = NULL;
}

static int stage(SDL_GPUTransferBuffer *transfer_buffer, const void *data, Uint32 size)
{
    void *mapped = SDL_MapGPUTransferBuffer(device, transfer_buffer, true);
    if (!mapped)
        return -1;
    memcpy(mapped, data, size);
    SDL_UnmapGPUTransferBuffer(device, transfer_buffer);
    return 0;
}

static int stage_input(const RasterInput *input)
{
    if (!input)
        return 0;
    if (input == staged_input && input->serial == staged_serial)
        return 1;
    staged_input = NULL;
    bool edge_marking = (input->scene.registers.control & RASTER_EDGE_MARKING) != 0;
    if (edge_marking && !sample_buffer) {
        sample_buffer = buffer(sample_bytes, SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_READ |
                                             SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_WRITE);
        if (!sample_buffer)
            return -1;
    }
    scene_bytes = offsetof(RasterScene, primitives) + input->polygon_count * sizeof(RasterPrimitive);
    tiles_bytes = offsetof(RasterTiles, indices) + input->tiles.offsets[input->tiles_used] * sizeof(unsigned short);
    tiles_bytes = (tiles_bytes + 3) & ~3u;
    if (stage(scene_upload, &input->scene, scene_bytes) || stage(tiles_upload, &input->tiles, tiles_bytes))
        return -1;
    staged_input = input;
    staged_serial = input->serial;
    staged_edge_marking = edge_marking;
    return 1;
}

int raster_metal_stage(unsigned int scale) { return stage_input(gpu3d_raster_input_scaled(scale)); }
int raster_metal_stage_wide(void) { return stage_input(gpu3d_wide_input()); }

SDL_GPUTexture *raster_metal_texture(unsigned int scale)
{
    return results[scale - 1];
}

static void copy_buffer(SDL_GPUCopyPass *pass, SDL_GPUTransferBuffer *from, SDL_GPUBuffer *to, Uint32 size)
{
    const SDL_GPUTransferBufferLocation src = {.transfer_buffer = from};
    const SDL_GPUBufferRegion dst = {.buffer = to, .size = size};
    SDL_UploadToGPUBuffer(pass, &src, &dst, true);
}

static SDL_GPUTexture *draw_target(SDL_GPUCommandBuffer *command, SDL_GPUTexture *result, RasterTarget target,
                                  unsigned int *done, unsigned int *queued)
{
    if (*done == staged_serial || *queued == staged_serial)
        return result;
    /* Encoding can cycle the output texture. Publish its new serial after submission. */
    *done = 0;
    *queued = staged_serial;

    SDL_GPUCopyPass *copy = SDL_BeginGPUCopyPass(command);
    copy_buffer(copy, scene_upload, scene_buffer, scene_bytes);
    copy_buffer(copy, tiles_upload, tiles_buffer, tiles_bytes);
    SDL_EndGPUCopyPass(copy);

    SDL_PushGPUComputeUniformData(command, 0, &target, sizeof target);
    unsigned int columns = (target.width + 7) / 8;
    unsigned int rows = RASTER_TILE_ROWS * target.scale;
    SDL_GPUBuffer *raster_inputs[] = {scene_buffer, tiles_buffer};
    const SDL_GPUStorageTextureReadWriteBinding image = {.texture = result, .cycle = true};
    /* Edge marking needs access to other pixels' depth and polygon ID. */
    if (!staged_edge_marking) {
        SDL_GPUComputePass *pass = SDL_BeginGPUComputePass(command, &image, 1, NULL, 0);
        SDL_BindGPUComputePipeline(pass, rasterize_resolved);
        SDL_BindGPUComputeStorageBuffers(pass, 0, raster_inputs, 2);
        SDL_DispatchGPUCompute(pass, columns, rows, 1);
        SDL_EndGPUComputePass(pass);
        return result;
    }

    const SDL_GPUStorageBufferReadWriteBinding samples = {.buffer = sample_buffer, .cycle = true};
    SDL_GPUComputePass *pass = SDL_BeginGPUComputePass(command, NULL, 0, &samples, 1);
    SDL_BindGPUComputePipeline(pass, rasterize);
    SDL_BindGPUComputeStorageBuffers(pass, 0, raster_inputs, 2);
    SDL_DispatchGPUCompute(pass, columns, rows, 1);
    SDL_EndGPUComputePass(pass);

    pass = SDL_BeginGPUComputePass(command, &image, 1, NULL, 0);
    SDL_GPUBuffer *resolve_inputs[] = {scene_buffer, sample_buffer};
    SDL_BindGPUComputePipeline(pass, resolve);
    SDL_BindGPUComputeStorageBuffers(pass, 0, resolve_inputs, 2);
    SDL_DispatchGPUCompute(pass, columns, rows, 1);
    SDL_EndGPUComputePass(pass);
    return result;
}

SDL_GPUTexture *raster_metal_draw(SDL_GPUCommandBuffer *command, unsigned int scale, MetalRasterDraws *draws)
{
    return draw_target(command, results[scale - 1], (RasterTarget){scale, RASTER_WIDTH * scale, RASTER_TILE_COLS, 0},
                       &cached.ds[scale - 1], &draws->ds[scale - 1]);
}

SDL_GPUTexture *raster_metal_draw_wide(SDL_GPUCommandBuffer *command, MetalRasterDraws *draws)
{
    return draw_target(command, wide, wide_target, &cached.wide, &draws->wide);
}

void raster_metal_submitted(const MetalRasterDraws *draws)
{
    for (unsigned int i = 0; i < RASTER_MAX_SCALE; i++)
        if (draws->ds[i])
            cached.ds[i] = draws->ds[i];
    if (draws->wide)
        cached.wide = draws->wide;
}

int raster_metal_verify(void)
{
    int staged = raster_metal_stage(1);
    if (staged <= 0)
        return staged;
    if (!readback) {
        readback = transfer(RASTER_WIDTH * RASTER_HEIGHT * sizeof(Uint32), SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD);
        if (!readback)
            return -1;
    }
    SDL_GPUCommandBuffer *command = SDL_AcquireGPUCommandBuffer(device);
    if (!command)
        return -1;
    MetalRasterDraws draws = {0};
    SDL_GPUTexture *image = raster_metal_draw(command, 1, &draws);
    SDL_GPUCopyPass *copy = SDL_BeginGPUCopyPass(command);
    const SDL_GPUTextureRegion src = {.texture = image, .w = RASTER_WIDTH, .h = RASTER_HEIGHT, .d = 1};
    const SDL_GPUTextureTransferInfo dst = {.transfer_buffer = readback};
    SDL_DownloadFromGPUTexture(copy, &src, &dst);
    SDL_EndGPUCopyPass(copy);
    SDL_GPUFence *fence = SDL_SubmitGPUCommandBufferAndAcquireFence(command);
    if (!fence)
        return -1;
    raster_metal_submitted(&draws);
    bool ready = SDL_WaitForGPUFences(device, true, &fence, 1);
    SDL_ReleaseGPUFence(device, fence);
    if (!ready)
        return -1;
    const Uint32 *pixels = SDL_MapGPUTransferBuffer(device, readback, false);
    if (!pixels)
        return -1;
    unsigned int mismatches = 0, worst = 0;
    int first_x = -1, first_y = -1;
    Uint32 first_gpu = 0, first_cpu = 0;
    for (int y = 0; y < RASTER_HEIGHT; y++) {
        for (int x = 0; x < RASTER_WIDTH; x++) {
            Uint32 raw = pixels[y * RASTER_WIDTH + x];
            Uint32 expected = gpu3d_color[y][x] | (Uint32)gpu3d_alpha[y][x] << 18;
            unsigned int delta = 0;
            for (int shift = 0; shift < 24; shift += 6) {
                int d = (int)(raw >> shift & 63) - (int)(expected >> shift & 63);
                unsigned int magnitude = d < 0 ? -d : d;
                delta = SDL_max(delta, magnitude);
            }
            worst = SDL_max(worst, delta);
            if (delta > 2) {
                if (!mismatches) {
                    first_x = x; first_y = y;
                    first_gpu = raw; first_cpu = expected;
                }
                mismatches++;
            }
        }
    }
    SDL_UnmapGPUTransferBuffer(device, readback);
    if (mismatches)
        fprintf(stderr, "display: Metal raster differs at %d,%d (Metal %08x CPU %08x), %u pixels above two levels, max %u\n",
                first_x, first_y, first_gpu, first_cpu, mismatches, worst);
    return mismatches ? -1 : 0;
}
