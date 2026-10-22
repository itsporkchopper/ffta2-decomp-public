#include "types.h"

typedef struct {
    u8 pad0[0x7c];
    void *o;
    u8 pad80[0x1cc - 0x80];
    void *c[2];
    u8 pad1d4[0x1fc - 0x1d4];
    u8 b1fc;
} Self;

extern void func_020b48f4(void *, s32);
extern void func_020b2658(void *);

void func_ov011_02134638(Self *self) {
    s32 i;
    func_020b48f4(self->o, 0);
    self->b1fc = 0;
    func_020b2658(self);
    i = 0;
    goto cond;
body:
    if (self->c[i] != 0) {
        func_020b2658(self->c[i]);
    }
    i++;
cond:
    if (i < 2) goto body;
}
