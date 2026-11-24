#include "types.h"

typedef struct {
    u8 pad0[0x7c];
    void *o;
    u8 pad80[0x1f4 - 0x80];
    s32 w1f4;
    u8 b1f8[4];
    u8 b1fc;
    u8 pad1fd[0x212 - 0x1fd];
    u16 h212;
    u8 pad214[0x21c - 0x214];
    u32 fl;
} Self;

extern s32 func_020e1190(void);
extern void func_020e10c8(void);
extern void func_020a2ae8(s32);
extern void func_020a0670(s32);
extern void func_020a0798(s32);
extern s32 func_ov011_0213f1fc(s32, void *, s32, s32, s32);
extern void UiObj_SetHitTestEnabled(void *, s32);

void func_ov011_02134d94(Self *self) {
    if (func_020e1190() != 0) {
        func_020e10c8();
        self->b1fc = 6;
    }
    func_020a2ae8(0xb);
    func_020a0670(1);
    func_020a0798(4);
    self->fl |= 0x4000;
    self->w1f4 = func_ov011_0213f1fc(self->h212, self->b1f8, 1, 0, 0);
    UiObj_SetHitTestEnabled(self->o, 0);
}
