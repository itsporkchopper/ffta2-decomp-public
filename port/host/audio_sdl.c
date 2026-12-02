#include "audio_sdl.h"

#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>

#include "spu.h"

static SDL_AudioDeviceID playback_device;
static SDL_AudioStream *stream;
static bool audio_initialized;
static bool cleanup_registered;
static int fast_forwarding;
static float playback_gain;
static Uint64 reconnect_at;

static void audio_close(void)
{
    spu_set_output(NULL);
    if (playback_device) {
        SDL_CloseAudioDevice(playback_device);
        playback_device = 0;
    }
    if (stream) {
        SDL_DestroyAudioStream(stream);
        stream = NULL;
    }
    if (audio_initialized) {
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
        audio_initialized = false;
    }
}

static void playback_failed(void)
{
    if (!reconnect_at)
        fprintf(stderr, "sound: SDL playback: %s\n", SDL_GetError());
    audio_close();
    reconnect_at = SDL_GetTicksNS() + SDL_NS_PER_SECOND;
}

void audio_device_removed(SDL_AudioDeviceID device)
{
    /* SDL can migrate its default device while keeping the logical device bound. */
    if (playback_device && device == playback_device) {
        SDL_SetError("Playback device was removed");
        playback_failed();
    }
}

static void queue_audio(const int16_t *samples, unsigned int frames)
{
    if (fast_forwarding)
        return;
    /* Bound the queue if the window is moved, minimized or its clock runs ahead. */
    const int frame_bytes = SPU_CHANNELS * (int)sizeof *samples;
    const int limit = SPU_SAMPLE_RATE / 8 * frame_bytes;
    int queued = SDL_GetAudioStreamQueued(stream);
    if (queued < 0) {
        playback_failed();
        return;
    }
    if (queued >= limit)
        return;
    unsigned int space = (unsigned int)((limit - queued) / frame_bytes);
    unsigned int accepted = SDL_min(frames, space);
    if (accepted && !SDL_PutAudioStreamData(stream, samples, (int)accepted * frame_bytes))
        playback_failed();
}

void audio_set_fast_forward(int enabled)
{
    if (enabled == fast_forwarding)
        return;
    fast_forwarding = enabled;
    if (enabled && stream && !SDL_ClearAudioStream(stream))
        playback_failed();
}

void audio_update(void)
{
    if (!cleanup_registered)
        return;
    if (stream) {
        if (!SDL_GetAudioStreamDevice(stream)) {
            SDL_SetError("Audio stream lost its playback device");
            playback_failed();
        }
        return;
    }
    if (SDL_GetTicksNS() < reconnect_at)
        return;
    const SDL_AudioSpec spec = { .format = SDL_AUDIO_S16, .channels = SPU_CHANNELS, .freq = SPU_SAMPLE_RATE };
    audio_initialized = SDL_InitSubSystem(SDL_INIT_AUDIO);
    if (audio_initialized)
        playback_device = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec);
    if (playback_device)
        stream = SDL_CreateAudioStream(&spec, NULL);
    if (!stream || !SDL_SetAudioStreamGain(stream, playback_gain) || !SDL_BindAudioStream(playback_device, stream)) {
        playback_failed();
        return;
    }
    reconnect_at = 0;
    spu_set_output(queue_audio);
}

void audio_open(int volume)
{
    if (!cleanup_registered) {
        if (atexit(audio_close) != 0) {
            fprintf(stderr, "sound: could not register SDL audio cleanup\n");
            return;
        }
        cleanup_registered = true;
    }
    playback_gain = volume / 100.0f;
    audio_update();
}
