#ifndef PORT_RASTER_METAL_H
#define PORT_RASTER_METAL_H

#include <SDL3/SDL_gpu.h>

#include "gpu3d_raster.h"

typedef struct {
    unsigned int ds[RASTER_MAX_SCALE], wide;
} MetalRasterDraws;

int raster_metal_open(SDL_GPUDevice *gpu, unsigned int scale, unsigned int wide_scale);
void raster_metal_close(void);
int raster_metal_stage(unsigned int scale);
int raster_metal_stage_wide(void); /* 1 when a recorded frame is ready, 0 before the first swap, -1 on error */
/* Zero the draw record for each command buffer and publish it after submission succeeds. */
SDL_GPUTexture *raster_metal_draw(SDL_GPUCommandBuffer *command, unsigned int scale, MetalRasterDraws *draws);
SDL_GPUTexture *raster_metal_draw_wide(SDL_GPUCommandBuffer *command, MetalRasterDraws *draws);
void raster_metal_submitted(const MetalRasterDraws *draws);
SDL_GPUTexture *raster_metal_texture(unsigned int scale);
int raster_metal_verify(void);

#endif
