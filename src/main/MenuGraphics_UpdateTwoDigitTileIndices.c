#include "types.h"
typedef struct { u8 pad[0x6c0]; u8 b6c0; u8 b6c1; u8 p1[0x6c4 - 0x6c2]; u32 f6c4; u32 f6c8; u8 p2[0x76d - 0x6cc]; u8 b76d; } M;
extern M data_02130510;
extern struct { u32 pad[7]; u32 f1c; } gMenuGraphicsSubDigitCharacterResource;
extern u32 FX_DivS32(u32, u32);
extern u32 FX_ModS32(u32, u32);
void MenuGraphics_UpdateTwoDigitTileIndices(s32 a)
{
    u32 r4 = 0xf000;
    u32 q, r;
    q = FX_DivS32(data_02130510.b6c0, 10) & 0xff;
    r = FX_ModS32(data_02130510.b6c0, 10) & 0xff;
    if (a == 0) {
        if (data_02130510.b6c0 == data_02130510.b6c1) return;
    }
    if (data_02130510.b76d != 0) r4 = 0xe000;
    data_02130510.b6c1 = data_02130510.b6c0;
    data_02130510.f6c4 = r4 | (gMenuGraphicsSubDigitCharacterResource.f1c + q * 2);
    data_02130510.f6c8 = r4 | (gMenuGraphicsSubDigitCharacterResource.f1c + r * 2);
}
