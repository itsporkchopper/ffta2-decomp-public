#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 *f8;
    u32 fc;
    u8 f10;
    u8 f11;
    u8 f12;
    u8 pad13;
    u32 f14;
    u32 pad18;
    u32 pad1c;
    u32 f20;
    u32 f24;
    u32 f28;
} G;

extern G data_02132410;

extern u32 func_0210aa94(u32 a);
extern void func_020e6410(s32 a, u32 b, u32 c);

void func_0210ab00(u32 a)
{
    u32 r = func_0210aa94(a);
    func_020e6410(3, data_02132410.f28 - r, r);
}
