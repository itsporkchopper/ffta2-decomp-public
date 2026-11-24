#include "types.h"
extern void Sound_PlayMenuEffect(u32 a);
s32 EventScript_OpPlayMenuEffect(u8 *self, u8 *p) {
    Sound_PlayMenuEffect(p[2]);
    return 0x10;
}
