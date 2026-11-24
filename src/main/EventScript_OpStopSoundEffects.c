#include "types.h"
extern s32 EventAudio_StopPlayer(s32 a);
s32 EventScript_OpStopSoundEffects(u8 *self) {
    if (EventAudio_StopPlayer(1) != 0) {
        *(volatile s32 *)(self + 8) = 1;
        return 0x12;
    }
    return 0x10;
}
