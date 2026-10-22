#include "types.h"

extern void func_020850f8(u32 id, u32 *a, u32 *b);
extern u32 func_02085498(u32 id, u32 v);

u8 func_ov007_021359e8(u16 id, s32 n)
{
    u32 b, a;
    s32 i = 0;
    u32 max = 0;
    u32 w;
    goto cond;
body:
    func_020850f8(id, &b, &a);
    w = func_02085498(id, a);
    if (w > max) {
        max = w;
    }
    id++;
    i++;
cond:
    if (i < n) goto body;
    max = (u16)(max + 12);
    if (max > 0xff) {
        max = 0xff;
    }
    return max;
}
