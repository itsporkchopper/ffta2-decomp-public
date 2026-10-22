#include "types.h"

typedef struct { u8 p0[2]; u16 f2; u16 f4; u16 f6; u8 p8[8]; u32 f10; u16 f14; u16 f16; u32 f18; u32 f1c; } G;
extern G data_ov013_021381e0;

void func_ov013_02132fc0(G *a)
{
    if (a->f4 == 0x10) {
        data_ov013_021381e0.f18 = 2;
    }
}
