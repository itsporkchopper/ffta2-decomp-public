#include "types.h"

typedef struct {
    u8 pad0[0x94];
    u8 h94[4];
    u32 a98;
    u32 a9c;
    u32 aa0;
    u32 aa4;
    s32 aa8;
    s32 aac;
    s32 ab0;
    s32 ab4;
    s32 ab8;
    s32 abc;
    s32 n : 4;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} S;

extern S data_0212903c[];

extern u32 func_0201fce4(u32, u32, u32, u32);
extern s32 func_0201fea0(u32);
extern void func_0201ffe8(u32);
extern S *func_02042080(u32, u32);

S *func_0204222c(u32 a, u32 b, u32 c, u32 d)
{
    u32 r = func_0201fce4(a, b, c, 1);
    if (func_0201fea0(r) == 0) {
        func_0201ffe8(r);
        return 0;
    }
    return func_02042080(r, d);
}
