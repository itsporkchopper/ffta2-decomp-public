#include "types.h"
extern struct { u16 h0; u16 p2; u32 f4; u32 f8; } data_02131bb8;
extern void func_02009594(void *, s32, s32);
extern void func_0202443c(void *);
void func_020f8e20(void)
{
    struct { u32 a[12]; } s;
    if (data_02131bb8.f8 == 0) return;
    func_02009594(&s, 0, 0x30);
    s.a[3] = data_02131bb8.f8;
    func_0202443c(&s);
}
