#ifndef PORT_PRESENT_METAL_H
#define PORT_PRESENT_METAL_H

#include <SDL3/SDL_gpu.h>

#include "layout.h"

typedef struct {
    SDL_GPUGraphicsPipeline *pipeline, *canvas_pipeline;
    SDL_GPUSampler *sampler;
} MetalPresenter;

int present_metal_open(MetalPresenter *presenter, SDL_GPUDevice *device, SDL_GPUTextureFormat format,
                       const Uint8 *code, size_t code_size);
void present_metal_close(MetalPresenter *presenter, SDL_GPUDevice *device);
void present_metal_panel(const MetalPresenter *presenter, SDL_GPUCommandBuffer *command,
                         SDL_GPUTexture *input, ViewRect source, SDL_GPUTexture *output,
                         ViewRect destination, SDL_GPULoadOp load);
/* Blend the premultiplied UI canvas into DESTINATION of OUTPUT. */
void present_metal_canvas(const MetalPresenter *presenter, SDL_GPUCommandBuffer *command,
                          SDL_GPUTexture *canvas, SDL_GPUTexture *output, ViewRect destination,
                          SDL_GPULoadOp load, SDL_FColor clear);

#endif
