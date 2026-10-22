#include "types.h"

typedef struct T { u8 pad[0xc]; void (*f0c)(u32); } T;
extern void func_0205373c(u32 a);
extern u32 func_0205355c(u32 a);
extern void func_0205361c(u32 *p);

void func_0201e80c(T *t, u32 *p, s32 flag)
{
    if (flag == 0) {
        func_0205373c(*p);
    }
    for (;;) {
        if (func_0205355c(*p) == 5) break;
        t->f0c(1);
    }
    func_0205361c(p);
}
