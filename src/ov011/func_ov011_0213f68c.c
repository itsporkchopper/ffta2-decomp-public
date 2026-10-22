#include "types.h"

typedef struct {
    u8 pad0[0xd0];
    s32 wd0;
    u8 padd4[0x5f0 - 0xd4];
    u16 h5f0;
    u8 pad5f2[0x60a - 0x5f2];
    u8 b60a;
    u8 b60b;
    u8 b60c;
    u8 pad60d[0x620 - 0x60d];
    s32 pad620 : 9;
    s32 f9 : 1;
} Self;

extern s32 func_0205355c(s32);
extern u16 func_02053a58(s32);
extern void func_0205373c(s32);
extern void func_020a2ae8(s32);
extern void func_0205361c(void *);
extern void func_020a0670(s32);

s32 func_ov011_0213f68c(Self *self) {
    switch (func_0205355c(self->wd0)) {
    case 7:
        self->h5f0 = func_02053a58(self->wd0);
        func_0205373c(self->wd0);
        break;
    case 9:
        self->h5f0 = 0xff;
        if (self->f9) {
            self->h5f0 = 0;
        }
        func_0205373c(self->wd0);
        break;
    case 2:
        func_020a2ae8(0xb);
        break;
    case 5:
        func_0205361c(&self->wd0);
        break;
    case 6:
        if (self->b60a == 0x35) {
            func_020a0670(0);
        }
        if (self->h5f0 == 0) {
            return self->b60a;
        }
        if (self->h5f0 == 2) {
            return self->b60c;
        }
        func_020a0670(0);
        return self->b60b;
    }
    return 0x18;
}
