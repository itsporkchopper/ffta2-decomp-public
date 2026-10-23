#include "types.h"

typedef struct T { u8 pad[0xc]; void (*f0c)(u32); } T;

extern u32 func_02089700(T *t, u32 a, u32 b);
extern u32 func_0201ead8(void);
extern u32 func_020ca450(void);
extern s32 func_020ca3f8(u8 *a, u8 *b);
extern void func_0201e80c(T *t, u32 *h, u32 f);

void func_020897c4(T *t, u32 a, u32 b)
{
    u32 h;
    u8 b1;
    u8 b0;
    u32 r8;
    h = func_02089700(t, a, b);
    for (;;) {
        r8 = func_0201ead8();
        if (func_020ca450() & 2) {
            if (func_020ca3f8(&b1, &b0) != 0) r8 = 1;
        }
        if ((r8 & 3) != 0) break;
        t->f0c(1);
    }
    func_0201e80c(t, &h, 0);
}
