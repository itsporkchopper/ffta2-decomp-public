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

extern void func_0201b458(void *);

void func_020425a8(S *s, s32 x, s32 y, s32 z)
{
    s->aa8 = 0;
    s->ab0 = 0;
    s->aac = 0;
    func_0201b458(s->h94);
}
