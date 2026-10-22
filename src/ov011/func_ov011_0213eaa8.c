#include "types.h"

typedef struct {
    u8 pad0[0x5e4];
    s32 w5e4;
} Self;

extern s32 func_020a1768(s32, s32);
extern void func_020e02a8(void);

void func_ov011_0213eaa8(Self *self) {
    if (self->w5e4 != -1) return;
    self->w5e4 = func_020a1768(1, 0x800);
    func_020e02a8();
}
