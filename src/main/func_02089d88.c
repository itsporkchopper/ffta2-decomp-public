#include "types.h"

typedef struct T { u8 pad[0xc]; void (*f0c)(u32); } T;

extern s32 func_0208959c(T *t, u32 a);
extern void func_02091f30(void);

s32 func_02089d88(T *t)
{
    s32 r = func_0208959c(t, 0x90c0);
    if (r != 0) return r;
    func_02091f30();
    return r;
}
