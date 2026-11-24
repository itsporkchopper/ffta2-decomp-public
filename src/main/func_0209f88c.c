#include "types.h"
extern s32 func_02091b04(void);
extern s32 AudioStream_GetVolumePercent(void);
extern void func_02020ef0(s32 a, s32 b);
s32 func_0209f88c(u8 *self, u8 *cmd) {
    s32 v;
    if (func_02091b04() == 0) return 0x10;
    v = cmd[2] != 0 ? 0x32 : 0x64;
    if (v == AudioStream_GetVolumePercent()) return 0x10;
    func_02020ef0(0x3c, v);
    if (v == 0x32) {
        *(s32 *)(self + 8) = 0x1e;
        return 0x12;
    }
    return 0x10;
}
