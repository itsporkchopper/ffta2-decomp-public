#include "types.h"

typedef struct {
    u8 pad0[0x5e4];
    s32 w5e4;
} Self;

extern void func_020a18a4(s32, s32 *);
extern void func_020e02a8(void);

void func_ov011_0213ead8(Self *self) {
    if (self->w5e4 == -1) return;
    func_020a18a4(1, &self->w5e4);
    self->w5e4 = -1;
    func_020e02a8();
}
