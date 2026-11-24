#include "types.h"
typedef struct { u8 p0[0x10]; u32 f10; u8 p1[8]; u32 f1c; u32 f20; u32 f24; } Q;
typedef struct { u32 head; Q *arr; u16 n; u16 fl; } S;
extern void func_02049120(void);
extern Q *Task_Create(u32 a, void (*f)(void), u32 b, s32 c);
extern u32 List_Append(u32 a, Q *q);
#pragma opt_strength_reduction off
void func_02049168(S *s, u32 a, u32 b, u32 c, s16 d, u32 e)
{
    s32 i = 0;
    goto cond;
body:
    {
        Q *q = (Q *)((u8 *)s->arr + i * 0x28);
        if (q->f10 == 0) {
            Q *r;
            q->f10 = a;
            q->f20 = b;
            q->f24 = c;
            r = Task_Create(5, func_02049120, e, d);
            q->f1c = (u32)r;
            *(Q **)((u8 *)r + 8) = q;
            s->head = List_Append(s->head, q);
            return;
        }
        i++;
    }
cond:
    if (i < ((volatile S *)s)->n) goto body;
}
#pragma opt_strength_reduction reset
