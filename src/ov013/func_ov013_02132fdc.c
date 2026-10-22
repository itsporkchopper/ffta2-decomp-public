#include "types.h"

typedef struct { u8 p0[2]; u16 f2; u16 f4; u16 f6; u8 p8[8]; u32 f10; u16 f14; u16 f16; u32 f18; u32 f1c; } G;
extern G data_ov013_021381e0;

void func_ov013_02132fdc(u32 v)
{
    if (data_ov013_021381e0.f1c == v) return;
    data_ov013_021381e0.f1c = v;
    data_ov013_021381e0.f10 = 0;
    data_ov013_021381e0.f6 = 0;
    data_ov013_021381e0.f2 = 0;
}
