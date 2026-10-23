#include "types.h"
extern void func_02057b94(void *a, s32 *b, s32 *c);
extern void func_02057bc8(void *a, s32 b, s32 c, s32 d);
extern void func_02057c68(void *a, void *b, s32 c, s32 d);
extern void func_0201f188(void *p);
typedef struct { u8 pad[0x14]; void *f14; u8 pad2[0xc]; u8 *f24; } O;
void func_0206f388(O *o, s32 a)
{
    u8 *g;
    void *p;
    s32 x, y;
    p = o->f14;
    g = o->f24;
    func_02057b94(p, &x, &y);
    func_02057bc8(p, x, y, a);
    func_02057c68(g + 0x9db8, p, x, y);
    func_0201f188(o->f14);
    o->f14 = 0;
}
