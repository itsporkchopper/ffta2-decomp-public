#include "types.h"

typedef struct {
    u8 pad0[4];
    void *f4;
    u8 pad8[0x35];
    u8 f3d;
} Ch;

extern Ch *func_0201a864(void *list, Ch *prev);
extern void func_0201a7a0(void *list, Ch *at, Ch *n);

void func_0201b97c(void *list, Ch *c)
{
    Ch *p = func_0201a864(list, 0);
    while (p != 0) {
        if (c->f3d < p->f3d) {
            break;
        }
        p = func_0201a864(list, p);
    }
    func_0201a7a0(list, p, c);
    c->f4 = list;
}
