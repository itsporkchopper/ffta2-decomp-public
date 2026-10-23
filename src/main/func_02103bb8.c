#include "types.h"
typedef struct { u8 pad[0xc]; u32 id; } N;
typedef struct { u8 pad[0x104]; N *list; u32 pad2; s32 f10c; void *f110; void *f114; } S;
extern void func_02103cf4(S *s, u32 id);
extern void func_0201dcb8(void *p);
extern void func_020a2738(s32 h);
void func_02103bb8(S *s)
{
    goto cond;
body:
    func_02103cf4(s, (u16)s->list->id);
cond:
    if (s->list != 0) goto body;
    if (s->f114 != 0) func_0201dcb8(s->f114);
    if (s->f110 != 0) func_0201dcb8(s->f110);
    if (s->f10c == -1) return;
    func_020a2738(s->f10c);
}
