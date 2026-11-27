#include "types.h"
extern void Graphics_RequestScreenFade(u8, s32, s32, s32);
void Graphics_RequestScreenFadeFromFlags(s32 a, s32 b, s32 c)
{
    s32 t = 3;
    if ((a & 0x30) != 0x30) {
        if ((a & 0x20) == 0x20) {
            t = 1;
        } else if ((a & 0x10) == 0x10) {
            t = 2;
        }
    }
    Graphics_RequestScreenFade(a & 0xf, t, b, c);
}
