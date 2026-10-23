#include "types.h"
typedef struct { u32 f0; u32 f4; u8 pad[0x514 - 8]; u32 f514; u8 f518; u8 pad2[0x520 - 0x519]; } S;
typedef struct { u8 pad[0x4774]; u32 cnt; S s[3]; } G;
extern G *data_0213050c;
extern S *func_020a58b4();
extern void func_02009594(void *p, u32 v, u32 n);
#pragma opt_strength_reduction off
S *func_020a59c8(u32 key)
{
    G *g = data_0213050c;
    s32 i = 0;
    S *p;
    goto cond;
body:
    if (key == g->s[i].f4) {
        g->s[i].f514 = 0;
        data_0213050c->s[i].f518 = 0;
        return &data_0213050c->s[i];
    }
    i++;
cond:
    if (i < 3) goto body;
    p = func_020a58b4();
    func_02009594(p, 0, 0x520);
    p->f0 = 1;
    p->f4 = key;
    *(u32 *)((u8 *)p + 0x51c) = data_0213050c->cnt;
    data_0213050c->cnt++;
    return p;
}
