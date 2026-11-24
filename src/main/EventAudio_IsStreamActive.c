#include "types.h"
extern s32 AudioStream_IsActive();
s32 EventAudio_IsStreamActive(void) { return AudioStream_IsActive(); }
