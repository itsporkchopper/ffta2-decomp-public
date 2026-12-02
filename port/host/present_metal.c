#include "present_metal.h"

_Static_assert(sizeof(ViewRect) == 16, "Metal presentation rectangle");

int present_metal_open(MetalPresenter *presenter, SDL_GPUDevice *device, SDL_GPUTextureFormat format,
                       const Uint8 *code, size_t code_size)
{
    SDL_GPUShaderCreateInfo info = {
        .code_size = code_size, .code = code, .entrypoint = "present_vertex",
        .format = SDL_GPU_SHADERFORMAT_MSL, .stage = SDL_GPU_SHADERSTAGE_VERTEX,
    };
    SDL_GPUShader *vertex = SDL_CreateGPUShader(device, &info);
    if (!vertex)
        return -1;
    info.entrypoint = "present_panel";
    info.stage = SDL_GPU_SHADERSTAGE_FRAGMENT;
    info.num_samplers = 1;
    info.num_uniform_buffers = 1;
    SDL_GPUShader *fragment = SDL_CreateGPUShader(device, &info);
    info.entrypoint = "present_canvas";
    SDL_GPUShader *canvas = SDL_CreateGPUShader(device, &info);
    if (!fragment || !canvas) {
        if (fragment) SDL_ReleaseGPUShader(device, fragment);
        if (canvas) SDL_ReleaseGPUShader(device, canvas);
        SDL_ReleaseGPUShader(device, vertex);
        return -1;
    }

    const SDL_GPUColorTargetDescription target = {.format = format};
    const SDL_GPUGraphicsPipelineCreateInfo config = {
        .vertex_shader = vertex, .fragment_shader = fragment,
        .primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST,
        .target_info = {.color_target_descriptions = &target, .num_color_targets = 1},
    };
    presenter->pipeline = SDL_CreateGPUGraphicsPipeline(device, &config);
    const SDL_GPUColorTargetDescription blended = {
        .format = format,
        .blend_state = {
            .enable_blend = true,
            .src_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE,
            .dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
            .color_blend_op = SDL_GPU_BLENDOP_ADD,
            .src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE,
            .dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
            .alpha_blend_op = SDL_GPU_BLENDOP_ADD,
        },
    };
    SDL_GPUGraphicsPipelineCreateInfo canvas_config = config;
    canvas_config.fragment_shader = canvas;
    canvas_config.target_info.color_target_descriptions = &blended;
    presenter->canvas_pipeline = SDL_CreateGPUGraphicsPipeline(device, &canvas_config);
    SDL_ReleaseGPUShader(device, canvas);
    SDL_ReleaseGPUShader(device, fragment);
    SDL_ReleaseGPUShader(device, vertex);
    if (!presenter->pipeline || !presenter->canvas_pipeline)
        return -1;
    const SDL_GPUSamplerCreateInfo sampler = {0};
    presenter->sampler = SDL_CreateGPUSampler(device, &sampler);
    return presenter->sampler ? 0 : -1;
}

void present_metal_close(MetalPresenter *presenter, SDL_GPUDevice *device)
{
    if (presenter->pipeline)
        SDL_ReleaseGPUGraphicsPipeline(device, presenter->pipeline);
    if (presenter->canvas_pipeline)
        SDL_ReleaseGPUGraphicsPipeline(device, presenter->canvas_pipeline);
    if (presenter->sampler)
        SDL_ReleaseGPUSampler(device, presenter->sampler);
    *presenter = (MetalPresenter){0};
}

void present_metal_panel(const MetalPresenter *presenter, SDL_GPUCommandBuffer *command,
                         SDL_GPUTexture *input, ViewRect source, SDL_GPUTexture *output,
                         ViewRect destination, SDL_GPULoadOp load)
{
    if (destination.w % source.w == 0 && destination.h % source.h == 0) {
        const SDL_GPUBlitInfo blit = {
            .source = {.texture = input, .x = source.x, .y = source.y, .w = source.w, .h = source.h},
            .destination = {.texture = output, .x = destination.x, .y = destination.y,
                            .w = destination.w, .h = destination.h},
            .load_op = load, .clear_color = {.a = 1}, .filter = SDL_GPU_FILTER_NEAREST,
        };
        SDL_BlitGPUTexture(command, &blit);
        return;
    }

    const ViewRect rectangles[] = {source, destination};
    const SDL_GPUColorTargetInfo target = {
        .texture = output, .clear_color = {.a = 1}, .load_op = load,
        .store_op = SDL_GPU_STOREOP_STORE,
    };
    const SDL_GPUViewport viewport = {
        .x = destination.x, .y = destination.y, .w = destination.w, .h = destination.h, .max_depth = 1,
    };
    const SDL_GPUTextureSamplerBinding sample = {.texture = input, .sampler = presenter->sampler};
    SDL_PushGPUFragmentUniformData(command, 0, rectangles, sizeof rectangles);
    SDL_GPURenderPass *pass = SDL_BeginGPURenderPass(command, &target, 1, NULL);
    SDL_BindGPUGraphicsPipeline(pass, presenter->pipeline);
    SDL_SetGPUViewport(pass, &viewport);
    SDL_BindGPUFragmentSamplers(pass, 0, &sample, 1);
    SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
    SDL_EndGPURenderPass(pass);
}

void present_metal_canvas(const MetalPresenter *presenter, SDL_GPUCommandBuffer *command,
                          SDL_GPUTexture *canvas, SDL_GPUTexture *output, ViewRect destination,
                          SDL_GPULoadOp load, SDL_FColor clear)
{
    const ViewRect rectangles[] = {destination, destination};
    const SDL_GPUColorTargetInfo target = {
        .texture = output, .clear_color = clear, .load_op = load, .store_op = SDL_GPU_STOREOP_STORE,
    };
    const SDL_GPUViewport viewport = {
        .x = destination.x, .y = destination.y, .w = destination.w, .h = destination.h, .max_depth = 1,
    };
    const SDL_GPUTextureSamplerBinding sample = {.texture = canvas, .sampler = presenter->sampler};
    SDL_PushGPUFragmentUniformData(command, 0, rectangles, sizeof rectangles);
    SDL_GPURenderPass *pass = SDL_BeginGPURenderPass(command, &target, 1, NULL);
    SDL_BindGPUGraphicsPipeline(pass, presenter->canvas_pipeline);
    SDL_SetGPUViewport(pass, &viewport);
    SDL_BindGPUFragmentSamplers(pass, 0, &sample, 1);
    SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
    SDL_EndGPURenderPass(pass);
}
