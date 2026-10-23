#include "types.h"
extern u32 func_020b4e18(u32 o, u32 m);
extern void func_02009650(u32 a, void *b, s32 n);
extern void func_0208a6a4(void *p, s32 a, s32 b);
extern s32 func_02048f1c(void *p);
extern void func_02058110(u32 o);
static inline BOOL has(u32 o, u32 m) {
    return (func_020b4e18(o, 8) & m) != 0;
}
void func_020622f8(u32 o, s32 x)
{
    u8 buf[12];
    if (!has(o, 0x20) && x != 0) {
        func_02009650(func_020b4e18(o, 0x27), buf, 0xc);
        func_0208a6a4(buf, 0xb, x);
        if (func_02048f1c(buf) != 0) return;
    }
    func_02058110(o);
}
