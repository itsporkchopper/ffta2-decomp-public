#include "types.h"

typedef struct T3 { u8 a, b, c; } T3;
extern T3 data_ov007_021421c8[];
extern BOOL func_020d0c50(u32 v);
extern u32 func_020195a4(u32 v);
extern u32 func_0201951c(u32 v);
extern u32 _fmul(u32 a, u32 b);

u16 func_ov007_0213300c(u8 *a, u8 *b)
{
    u8 *d = (u8 *)data_ov007_021421c8;
    s32 v = a[0x2e];
    u32 t = (d + (v % 10) * 3)[(u32)b];
    if (t != 0) {
        v = t;
    }
    if (func_020d0c50(4) == 0) {
        return func_0201951c(func_020195a4(v));
    }
    return func_0201951c(_fmul(0x3fc00000, func_020195a4(v)));
}
