#include "types.h"

typedef struct {
    u8 pad[0x1c];
    s32 f1c;
    u8 pad2[0x38 - 0x20];
} E;

typedef struct {
    u32 f0;
    u32 f4;
    u32 *f8;
    u8 padc[0x1c - 0xc];
    E e[1];
} T;

extern u32 Text_GetLineListBufferSize(u32 n);
extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern u32 *Task_Create(void *a, void *b, s32 c, s32 d);
extern void Text_DrawLineListTask(void *);

void Text_InitLineList(T *t, u32 n, void *h)
{
    u32 i;
    MI_CpuFill8(t, 0, Text_GetLineListBufferSize(n));
    t->f4 = n;
    t->f8 = Task_Create(h, Text_DrawLineListTask, 0, 0xb9);
    t->f8[2] = (u32)t;
    i = 0;
    goto cond;
body:
    *(s32 *)((u8 *)t + i * 0x38 + 0x1c) = -1;
    i = (u16)(i + 1);
cond:
    if (i < n) goto body;
}
