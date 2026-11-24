#include "types.h"

typedef struct {
    u8 pad0[0x24];
    u8 x24[0x21c - 0x24];
    s32 pad21c : 21;
    s32 f21 : 1;
} Self;

extern u8 *UiElement_FindById(void *, s32);
extern void func_020b039c(void *);

s32 func_ov011_0213b58c(Self *self) {
    if (self->f21) {
        func_020b039c(UiElement_FindById(self->x24, 0x10));
    }
    return 0;
}
