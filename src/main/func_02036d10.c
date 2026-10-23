#include "types.h"

typedef struct {
    u8 pad0[0x18];
    u32 f18, f1c;
    u8 pad1[0xa0 - 0x20];
    u8 a0, a1, a2;
    u8 fl : 1;
    u16 a4, a6, a8, aa;
    u8 pad2[4];
    u32 b0, b4, b8, bc;
    u8 c0, c1;
} N;

extern void func_02030454(u32);
extern s32 func_020a18a4(s32, void *);

void func_02036d10(N *n) {
    if (n->fl == 0) {
        if (n->b0 != 0) func_02030454(n->b0);
        if (n->b4 != 0) func_02030454(n->b4);
        if (n->b8 != -1) {
            if (func_020a18a4(1, &n->b8) == 0) {
                if (func_020a18a4(2, &n->b8) == 0) {
                    func_020a18a4(0, &n->b8);
                }
            }
        }
        if (n->bc != -1) {
            func_020a18a4(3, &n->bc);
        }
    }
    n->a0 = 0;
    n->a1 = 0;
    n->a2 = 0;
    n->a4 = 0;
    n->a6 = 0;
    n->a8 = 0;
    n->aa = 0;
    n->b0 = 0;
    n->b4 = 0;
    n->f18 = 0;
    n->f1c = 0;
    n->fl = 0;
    n->c0 = 0;
    n->c1 = 0;
}
