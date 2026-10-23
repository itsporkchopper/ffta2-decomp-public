#include "types.h"

typedef struct {
    u8 pad[0x3fc];
    void *f3fc;
    void *f400;
} O;

extern u32 func_0210bcec(void *p);
extern void func_0210bdd0(void *p, u32 v);

void func_0210c2a0(O *o)
{
    void *a = o->f3fc;
    if (a == 0 || o->f400 == 0) return;
    func_0210bdd0(o->f400, func_0210bcec(a));
}
