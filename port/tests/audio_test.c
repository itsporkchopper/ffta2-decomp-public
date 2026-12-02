#include <SDL3/SDL.h>
#include <assert.h>
#include <stdlib.h>

#include "audio_sdl.h"
#include "spu.h"

static bool fail_clear, fail_open;

static SDL_AudioDeviceID open_audio_device(SDL_AudioDeviceID device, const SDL_AudioSpec *spec)
{
    if (fail_open) {
        SDL_SetError("synthetic device open failure");
        return 0;
    }
    return SDL_OpenAudioDevice(device, spec);
}

static bool clear_audio_stream(SDL_AudioStream *stream)
{
    if (fail_clear)
        return SDL_SetError("synthetic clear failure");
    return SDL_ClearAudioStream(stream);
}

#define SDL_ClearAudioStream clear_audio_stream
#define SDL_OpenAudioDevice open_audio_device
#include "../host/audio_sdl.c"
#undef SDL_OpenAudioDevice
#undef SDL_ClearAudioStream

static SpuOutput output;

void spu_set_output(SpuOutput sink)
{
    output = sink;
}

static void remove_device(SDL_AudioDeviceID id)
{
    SDL_Event removed = {.adevice = {.type = SDL_EVENT_AUDIO_DEVICE_REMOVED, .which = id}};
    assert(SDL_PushEvent(&removed));
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_AUDIO_DEVICE_REMOVED)
            audio_device_removed(event.adevice.which);
    }
    audio_update();
}

int main(void)
{
    assert(SDL_Init(SDL_INIT_EVENTS));
    assert(atexit(SDL_Quit) == 0);
    assert(SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER, "missing-test-driver", SDL_HINT_OVERRIDE));
    audio_update();
    assert(!output && !reconnect_at);
    audio_open(35);
    assert(!output);

    assert(SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER, "dummy", SDL_HINT_OVERRIDE));
    audio_update();
    assert(!output);
    SDL_Delay(1100);
    fail_open = true;
    audio_update();
    assert(!output && !SDL_WasInit(SDL_INIT_AUDIO));
    assert(SDL_WasInit(SDL_INIT_EVENTS));

    fail_open = false;
    assert(SDL_InitSubSystem(SDL_INIT_AUDIO));
    reconnect_at = SDL_GetTicksNS();
    audio_update();
    assert(output);
    assert(SDL_strcmp(SDL_GetCurrentAudioDriver(), "dummy") == 0);
    SDL_QuitSubSystem(SDL_INIT_AUDIO);
    assert(SDL_WasInit(SDL_INIT_AUDIO) && SDL_GetAudioStreamDevice(stream));

    assert(SDL_PauseAudioStreamDevice(stream));
    int16_t samples[256 * SPU_CHANNELS] = {0};
    for (int i = 0; i < 20; i++)
        output(samples, 256);
    const int limit = SPU_SAMPLE_RATE / 8 * SPU_CHANNELS * (int)sizeof(int16_t);
    assert(SDL_GetAudioStreamQueued(stream) == limit);

    audio_set_fast_forward(1);
    assert(SDL_GetAudioStreamQueued(stream) == 0);
    output(samples, 256);
    assert(SDL_GetAudioStreamQueued(stream) == 0);
    audio_set_fast_forward(0);
    output(samples, 256);
    assert(SDL_GetAudioStreamQueued(stream) == (int)sizeof samples);

    assert(SDL_InitSubSystem(SDL_INIT_AUDIO));
    SDL_UnbindAudioStream(stream);
    assert(!SDL_GetAudioStreamDevice(stream));
    audio_update();
    assert(!output && !stream);
    assert(SDL_WasInit(SDL_INIT_AUDIO));
    SDL_QuitSubSystem(SDL_INIT_AUDIO);
    assert(!SDL_WasInit(SDL_INIT_AUDIO));
    audio_update();
    assert(!output && !stream);
    reconnect_at = SDL_GetTicksNS();
    audio_update();
    assert(output && stream && SDL_GetAudioStreamDevice(stream));
    assert(SDL_GetAudioStreamGain(stream) == 0.35f);

    int count = 0;
    SDL_AudioDeviceID *physical = SDL_GetAudioPlaybackDevices(&count);
    assert(physical && count >= 1 && physical[0] != playback_device);
    remove_device(physical[0]);
    SDL_free(physical);
    assert(output && stream);
    SDL_AudioDeviceID disconnected = playback_device;
    remove_device(disconnected);
    assert(!output && !stream);
    audio_update();
    assert(!output && !stream);
    reconnect_at = SDL_GetTicksNS();
    audio_update();
    assert(output && stream && playback_device != disconnected);
    assert(SDL_GetAudioStreamGain(stream) == 0.35f);
    remove_device(disconnected);
    assert(output && stream);

    fail_clear = true;
    audio_set_fast_forward(1);
    assert(!output && !stream);
    fail_clear = false;
    reconnect_at = SDL_GetTicksNS();
    audio_update();
    assert(output && stream && SDL_GetAudioStreamDevice(stream));
    assert(SDL_PauseAudioStreamDevice(stream));
    output(samples, 256);
    assert(SDL_GetAudioStreamQueued(stream) == 0);
    audio_set_fast_forward(0);
    output(samples, 256);
    assert(SDL_GetAudioStreamQueued(stream) == (int)sizeof samples);

    audio_close();
    audio_close();
    assert(!output && !stream && !SDL_WasInit(SDL_INIT_AUDIO));
    assert(SDL_WasInit(SDL_INIT_EVENTS));
    return 0;
}
