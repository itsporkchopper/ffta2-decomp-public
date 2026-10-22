#include "types.h"
typedef struct E { u32 a; u32 b; } E;
typedef struct S { u8 pad[0x3c]; s32 f3c; s32 f40; s32 f44; s32 f48; u8 f4c[1]; } S;
extern E data_021246f4[];
extern u32 func_0200a6bc(s32 a);
extern void func_02009c30(u32 a, u32 b, u32 c);
void func_0201bc8c(S *s, s32 v)
{
    u32 ch;
    s32 i;
    s->f3c = v;
    for (i = 0; i < s->f48; i++) {
        s32 r;
        ch = s->f4c[i];
        r = func_0200a6bc(s->f3c + data_021246f4[ch].b);
        func_02009c30(1 << ch, r & 0xff, r >> 8);
    }
}
