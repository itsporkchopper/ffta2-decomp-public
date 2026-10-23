#include "types.h"

typedef struct O {
    u32 f0;
    struct O *parent;
    struct O *child[4];
    u8 count;
    u8 idx;
    u8 pad1a[0x78 - 0x1a];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 pad8 : 2;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} O;

extern O *func_020b1e0c(O *n, void *out);
extern void func_020b1e98(void *o);
extern void func_020b1ef4(O *n, O *c);

void func_020b1f68(O *self)
{
    O *p;
    O *par;
    void *out;

    if (self->count != 0) {
        p = self;
        for (;;) {
            p = func_020b1e0c(p, &out);
            if (p == 0) break;
            if (out != 0) {
                func_020b1e98(out);
            }
        }
    }
    par = self->parent;
    func_020b1e98(self);
    if (par == 0) {
        return;
    }
    func_020b1ef4(par, self);
}
