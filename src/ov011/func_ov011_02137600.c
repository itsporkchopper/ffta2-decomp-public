#include "types.h"

typedef struct {
    u8 pad0[0x204];
    u32 w204;
    u32 w208;
} Self;

extern u8 *func_ov011_021345dc(Self *);
extern u32 func_020b4e18(u8 *, s32);

u8 func_ov011_02137600(Self *self) {
    u8 *o = func_ov011_021345dc(self);
    u8 r = 0;
    switch (self->w208 - 0x60) {
    case 0:
        r = func_020b4e18(o, 0xa);
        break;
    case 1:
        r = func_020b4e18(o, 0xb);
        break;
    case 2:
        r = 0x56;
        break;
    case 5:
        r = self->w204;
        break;
    }
    return r;
}
