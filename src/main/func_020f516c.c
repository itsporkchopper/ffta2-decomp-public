#pragma opt_propagation off
#include "types.h"
typedef struct { u8 f0; u8 n; u16 f2; u16 ids[8]; u8 pad[8]; } S;
extern s32 func_020f2478(u32 id, S *o);
extern s32 func_020d0bf8(u32 v);
extern void func_020d0c20(u32 v, u32 f);
s32 func_020f516c(u32 id)
{
    S s;
    s32 n;
    s32 i;
    s32 r;
    u32 one;
    u16 *ids;
    r = 0;
    n = func_020f2478(id, &s);
    if (func_020d0bf8((u16)(id + 0x2e0)) == 0) r = 1;
    if (id != s.f2) return 0;
    i = 0;
    ids = s.ids;
    one = 1;
    goto cond;
body:
    func_020d0c20((u16)(ids[i] + 0x2e0), one);
    i++;
cond:
    if (i < n) goto body;
    return r;
}
