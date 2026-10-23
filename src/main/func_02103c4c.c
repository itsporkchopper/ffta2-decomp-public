#include "types.h"
typedef struct { u8 pad[8]; s32 cnt; s32 id; s32 f10; s32 f14; } E;
typedef struct { u8 pad[0x100]; void *l100; void *l104; } S;
extern E *func_02041624(void *l, u32 id);
extern E *func_02103c1c(S *s);
extern void *func_020415a0(void *l, E *e);
s32 func_02103c4c(S *s, u32 id)
{
    E *e = func_02041624(s->l104, id);
    if (e != 0) {
        e->cnt++;
        return 1;
    }
    e = func_02041624(s->l100, id);
    if (e != 0) {
        e->cnt++;
        return 1;
    }
    if (id == 0) return 0;
    e = func_02103c1c(s);
    if (e == 0) return 0;
    e->cnt++;
    e->id = id;
    e->f10 = 0x1f;
    e->f14 = 0x1f;
    s->l100 = func_020415a0(s->l100, e);
    return 1;
}
