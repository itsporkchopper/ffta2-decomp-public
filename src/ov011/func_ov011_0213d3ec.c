#include "types.h"

typedef struct {
    u8 pad0[0x620];
    s32 pad : 8;
    s32 f9 : 1;
} Self;

extern s32 func_020e0cf0(s32);
extern void UiTextPanel_Show(s32, s32, s32, s32);
extern void func_020e0bfc(s32, s32);

void func_ov011_0213d3ec(Self *self) {
    if (func_020e0cf0(0x23) != 4) {
        UiTextPanel_Show(0, 0x23, 0x23bf, 0);
    }
    if (self->f9) {
        func_020e0bfc(0x23, 0);
    } else {
        func_020e0bfc(0x23, 1);
    }
}
