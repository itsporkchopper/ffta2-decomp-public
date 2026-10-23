#include "types.h"
typedef struct { u8 lo : 4; u8 f : 3; u8 b1; u8 b2; u8 b3; } R;
extern R *func_020f21b8(u32 id);
extern s32 func_020f2330(R *r);
extern void func_02009650(void *dst, void *src, u32 n);
void func_020f506c(u32 id, u8 *p, u8 v)
{
    R *r = func_020f21b8(id);
    if (func_020f2330(r) == 0) return;
    func_02009650(p, &r->b3, 1);
    if (v == 0) return;
    r->f = v;
}
