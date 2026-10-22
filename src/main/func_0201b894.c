#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    u8 f1c[0x10];
    u8 f2c;
} Ch;

extern void func_0201ba20(Ch *c);
extern void func_0201d590(void *p, u32 a, u32 b);
extern void func_0201bb94(Ch *c, u32 a);

void func_0201b894(Ch *c, u32 flag)
{
    if (c == 0 || c->f2c == 0) {
        return;
    }
    if (flag == 0) {
        func_0201ba20(c);
        return;
    }
    func_0201d590(c->f1c, 0, flag);
    func_0201bb94(c, 0);
    c->f2c = 2;
}
