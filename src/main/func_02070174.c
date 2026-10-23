#include "types.h"
typedef struct { u32 a, b; } E;
typedef struct { E e[5]; u8 pad[0x10]; u32 f38; u8 pad2[0xa]; s8 f46; } Q;
extern void func_0203a800(void);
extern void func_0201ffe8(u32 a);
extern void func_0201f188(u32 a);
extern void func_020ebf64(void *a);
extern void func_02009594(void *p, s32 v, s32 n);
void func_02070174(Q *q)
{
    s32 i;
    q->f46 = q->f46 - 1;
    if (q->f46 != 0) return;
    if (q->f38 != 0) func_0203a800();
    i = 0;
    goto cond;
body:
    if (q->e[i].a != 0) func_0201ffe8(q->e[i].a);
    if (q->e[i].b != 0) func_0201f188(q->e[i].b);
    i++;
cond:
    if (i < 5) goto body;
    func_020ebf64((u8 *)q + 0x28);
    func_02009594(q, 0, 0x88);
}
