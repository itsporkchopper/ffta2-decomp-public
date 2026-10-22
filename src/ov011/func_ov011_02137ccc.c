#include "types.h"

typedef struct {
    u8 pad0[0x21c];
    s32 lo : 20;
    s32 f20 : 1;
    s32 f21 : 1;
} Self;

extern void *func_020b1888(void *, s32);
extern void func_020b039c(void *);

s32 func_ov011_02137ccc(Self *self) {
    if (self->f21) {
        void *p;
        if (self->f20) {
            p = func_020b1888((u8 *)self + 0x24, 0x15);
        } else {
            p = func_020b1888((u8 *)self + 0x24, 0x10);
        }
        func_020b039c(p);
    }
    return 0;
}
