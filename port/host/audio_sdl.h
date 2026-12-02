#ifndef PORT_AUDIO_SDL_H
#define PORT_AUDIO_SDL_H

#include <SDL3/SDL_audio.h>

void audio_open(int volume); /* SDL playback for the window, if a device is available */
void audio_update(void); /* Retry an unavailable playback stream from the window loop. */
void audio_device_removed(SDL_AudioDeviceID device);
void audio_set_fast_forward(int enabled);

#endif
