#include "types.h"

typedef struct G {
    u8 pad0[8];
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    u8 pad1[0x2d0 - 0x18];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
} G;

extern G data_0212eb3c;
extern s32 Graphics_CalculateFadeStep(s32 a, s32 b);

void Graphics_ConfigureScreenBrightnessFade(u32 mask, s32 unused, s32 v, s32 w)
{
    if (mask & 1) {
        if (data_0212eb3c.b1) {
            data_0212eb3c.b1 = 0;
        } else {
            data_0212eb3c.f8 = v;
            data_0212eb3c.f10 = Graphics_CalculateFadeStep(1, w);
            data_0212eb3c.b0 = 0;
        }
    }
    if (mask & 2) {
        if (data_0212eb3c.b2) {
            data_0212eb3c.b2 = 0;
            return;
        }
        data_0212eb3c.fc = v;
        data_0212eb3c.f14 = Graphics_CalculateFadeStep(2, w);
    }
}
