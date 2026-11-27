#include "types.h"

extern struct { u8 pad[0x2c0]; s32 f2c0; s8 f2c4; u8 p2[3]; s32 f2c8; s8 f2cc; } data_0212eb3c;
extern void Graphics_SetScreenBlendBrightness(s32 a, s32 b);

void Graphics_FlushPendingScreenBrightness(void)
{
    if (data_0212eb3c.f2c0 != 0) {
        data_0212eb3c.f2c0 = 0;
        Graphics_SetScreenBlendBrightness(data_0212eb3c.f2c4, 2);
    }
    if (data_0212eb3c.f2c8 != 0) {
        data_0212eb3c.f2c8 = 0;
        Graphics_SetScreenBlendBrightness(data_0212eb3c.f2cc, 4);
    }
}
