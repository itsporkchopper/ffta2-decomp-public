#include "types.h"

typedef struct T { u8 pad[0xc]; void (*f0c)(u32); } T;

extern void func_0208ab40(u32 a, u32 b);
extern s32 func_0208abb8(void);

s32 func_02089e6c(T *t)
{
    func_0208ab40(0, 0);
    for (;;) {
        if (func_0208abb8() != 0) break;
        t->f0c(1);
    }
    return 0;
}
