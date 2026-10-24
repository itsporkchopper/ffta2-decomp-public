#pragma opt_common_subs off
#pragma opt_loop_invariants off
#include "types.h"

typedef struct { u8 b0; u8 pad; u16 h2; u32 w4; } T;

extern void func_0201c0ec(void);
extern T *func_0201c2d0(u32 i);
extern void func_0201b38c(u32 i, u32 v);
extern void func_0201b3ac(u32 i, u32 v);
extern u32 func_0201b3c4(u32 i, u32 a, u32 b);


u32 func_0201cef0(u32 a)
{
    s32 i;
    T *p;
    s32 j;
    func_0201c0ec();
    for (i = 0; i < 0x20; i++) {
        p = func_0201c2d0(i);
        if (p != 0) {
            func_0201b38c(i, p->b0);
            func_0201b3ac(i, p->h2);
            if (p->w4 != 0 && a != 0) {
                for (j = 0; j < p->b0; j++) {
                    if (func_0201b3c4(i, a, p->w4) == 0) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}
