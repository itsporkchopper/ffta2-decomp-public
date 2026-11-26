#include "types.h"

extern struct { u8 f0, f1; u8 pad_a[2]; u16 h4; u8 pad_b[2]; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; u32 f28; u32 f2c; u32 f30; u32 f34; u32 f38; u8 pad_c[0x5a]; u16 h96; u8 pad_d[4]; u32 f9c; } gItemInfoState;
extern s32 MenuTransition_Start(s32 a, s32 b);
extern void ItemInfo_SetUnit(s32 a);

s32 ItemInfo_RequestUnitTransition(s32 a, s32 b)
{
    s32 r;
    if (gItemInfoState.f28 == 0) {
        return 0;
    }
    if (b != 0) {
        r = MenuTransition_Start(8, 0);
    } else {
        r = MenuTransition_Start(0x10, 0);
    }
    ItemInfo_SetUnit(a);
    return r;
}
