#include "types.h"

typedef struct { u16 f0; u16 f2; u16 pad[6]; u16 f10; } E;
typedef struct { u16 f0; u16 f2; } R;
extern E *ItemData_GetRecord(u32);
extern R *func_020cb400(u32);
extern R *func_020cb444(u32);
extern s32 func_0210ac3c(u32);
#pragma opt_lifetimes off

u32 ItemMenu_GetSellPrice(u32 a)
{
    float m;
    float v;
    s32 f;
    if (func_0210ac3c(a) != 0) m = 1.2f; else m = 1.0f;
    if (a != 0 && a < 0x19c) f = 1; else f = 0;
    if (f != 0) {
        v = (float)ItemData_GetRecord(a)->f10;
        v *= m;
        return (u32)v;
    }
    if (a >= 0x19c && a < 0x1af) f = 1; else f = 0;
    if (f != 0) {
        v = (float)func_020cb400(a)->f2;
        v *= m;
        return (u32)v;
    }
    if (a >= 0x1af && a < 0x1af + 0xcc) f = 1; else f = 0;
    if (f == 0) return 0;
    v = (float)func_020cb444(a)->f2;
    v *= m;
    return (u32)v;
}
