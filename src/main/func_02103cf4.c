#include "types.h"
typedef struct { u8 pad[8]; s32 cnt; u32 id; s32 f10; } E;
typedef struct { u8 pad[0x100]; void *l100; void *l104; } S;
extern E *func_02041624(void *l, u32 id);
extern void *func_020415ec(void *l, E *e);
extern void func_020a24f8(s32 h);
void func_02103cf4(S *s, u32 id)
{
    E *e = func_02041624(s->l100, id);
    if (e != 0) {
        e->cnt--;
        return;
    }
    e = func_02041624(s->l104, id);
    e->cnt--;
    if (e->cnt > 0) return;
    s->l104 = func_020415ec(s->l104, e);
    if (e->f10 == -1) return;
    func_020a24f8(e->f10);
}
