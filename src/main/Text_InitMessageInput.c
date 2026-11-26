#include "types.h"

typedef struct S {
    u8 pad0[0x150]; u8 f150; u8 pad3[0xb]; u8 f15c_0 : 1;
} S;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void Msg_GetString(void *a, void *b, void *c);

void Text_InitMessageInput(void *a, S *s)
{
    MI_CpuFill8(s, 0, 0x160);
    s->f15c_0 = 1;
    s->f150 = 0x1f;
    *(u16 *)((u8 *)s + 0x152) = 0x7fff;
    Msg_GetString(a, (u8 *)s + 0xc, (u8 *)s + 0x148);
}
