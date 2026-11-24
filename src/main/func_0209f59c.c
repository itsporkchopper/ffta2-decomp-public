#include "types.h"
extern s32 func_0209179c(u8 a);
extern void SndPlayer_FadeVolume(s32 a, s32 b, s32 c);
s32 func_0209f59c(u8 *self, u8 *cmd) {
    s32 r = func_0209179c(cmd[5] != 0 ? 2 : 1);
    if (r == 0) return 0x10;
    *(s32 *)(self + 8) = cmd[2] | (cmd[3] << 8);
    SndPlayer_FadeVolume(r, *(s32 *)(self + 8), cmd[4]);
    return 0x12;
}
