#include "types.h"
extern void Sound_PlayMenuEffect(u32 a);
s32 func_0209e65c(u8 *self, u8 *p) {
    Sound_PlayMenuEffect(p[2]);
    return 0x10;
}
