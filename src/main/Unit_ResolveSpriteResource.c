#include "types.h"
extern u32 Unit_GetProperty(u32 o, u32 m);
extern void MI_CpuCopy8(u32 a, void *b, s32 n);
extern void BitArray_Set(void *p, s32 a, s32 b);
extern s32 func_02048f1c(void *p);
extern void func_02058110(u32 o);
static inline BOOL has(u32 o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}
void Unit_ResolveSpriteResource(u32 o, s32 x)
{
    u8 buf[12];
    if (!has(o, 0x20) && x != 0) {
        MI_CpuCopy8(Unit_GetProperty(o, 0x27), buf, 0xc);
        BitArray_Set(buf, 0xb, x);
        if (func_02048f1c(buf) != 0) return;
    }
    func_02058110(o);
}
