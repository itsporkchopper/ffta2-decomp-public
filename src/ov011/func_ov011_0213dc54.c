#include "types.h"

typedef struct {
    u8 pad0[0x605];
    u8 b605;
    u8 b606;
} Self;

extern void func_02084d38(u8);

void func_ov011_0213dc54(Self *self) {
    if (self->b605 != 0xff) {
        func_02084d38(self->b605);
        self->b605 = 0xff;
    }
    if (self->b606 != 0xff) {
        func_02084d38(self->b606);
        self->b606 = 0xff;
    }
}
