#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} T;

extern u32 Text_GetLineListBufferSize(u32 n);
extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern void Task_Kill(u32 p);
extern void Heap_FreeById(s32 a, void *b);

void Text_ReleaseLineList(T *t)
{
    u32 n;
    u32 i;
    if (t->f8 != 0) {
        Task_Kill(t->f8);
        t->f8 = 0;
    }
    i = 0;
    n = (u16)t->f4;
    goto cond;
body:
    {
        u32 off = i * 0x38;
        if (*(s32 *)((u8 *)t + 0x1c + off) != -1) {
            Heap_FreeById(1, (u8 *)t + 0x1c + off);
        }
    }
    i = (u16)(i + 1);
cond:
    if (i < n) goto body;
    MI_CpuFill8(t, 0, Text_GetLineListBufferSize(n));
    t->f4 = n;
}
