#include "types.h"
#pragma opt_lifetimes off
typedef struct { u8 st : 4; u8 hi : 4; u8 b1; u8 b2; } R;
typedef struct { u8 type; u8 pad[0xc]; u8 b0d; } T;
typedef struct { u8 type, flag, th; } E;
extern const E data_0211b1e8[];
extern R *func_020f21b8(u32 id);
extern T *func_020cb288(u32 id);
extern BOOL func_020f3234(u32 id);
extern s32 func_020d0bf8(u16 id);
u32 func_020f32c0(u32 id)
{
    u16 k;
    const E *tab;
    u32 i;
    R *r;
    T *t;
    const E *e;
    r = func_020f21b8(id);
    t = func_020cb288(id);
    if (t->type != 1 && t->type != 2) return 8;
    if (r->st != 1 && r->st != 2) goto r8;
    if (func_020f3234(id) != 0) goto ok;
    return 8;
r8:
    return 8;
ok:
    i = 0;
    k = id + 0x2e0;
    tab = data_0211b1e8;
    goto cond;
body:
    e = &tab[i];
    if (t->type == e->type) {
        if (e->flag != 0 || func_020d0bf8(k) == 0) {
            if (e->th == 0xff) goto found;
            if (r->st != 2) goto found;
            if ((s32)(t->b0d - r->b1) >= e->th) goto next;
found:
            return i;
        }
    }
next:
    i = (u8)(i + 1);
cond:
    if (i < 6) goto body;
    return 7;
}
