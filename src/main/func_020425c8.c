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

extern S *func_02042058(u32);
extern void func_02009594(void *, u32, u32);
extern void func_02009650(void *, void *, u32);
extern void func_0201b4c4(void *);

S *func_020425c8(u32 a, u32 b)
{
    S *src = func_02042058(b);
    S *s;
    func_02009594(func_02042058(a), 0, 0xc4);
    s = func_02042058(a);
    s->n = 1;
    s->f4 = 1;
    s->aa4 = a;
    func_02009650(src, s, 0x94);
    func_0201b4c4(s->h94);
    return s;
}
