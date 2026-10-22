#include "types.h"

typedef struct {
    u8 pad0[0x7c];
    void *o;
    u8 pad80[0x1fc - 0x80];
    s8 b1fc;
    s8 b1fd;
} Self;

extern void func_020b48f4(void *, s32);

void func_ov011_02134688(Self *self) {
    self->b1fc = self->b1fd;
    if (self->o == 0) {
        return;
    }
    if (self->b1fc != 0) {
        return;
    }
    func_020b48f4(self->o, 1);
}
