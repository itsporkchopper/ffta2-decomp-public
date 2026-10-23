#include "types.h"
extern u8 *data_ov004_0213e0c8[];
extern u8 *func_020b1084(void *a, u32 b, s32 c, void *d);
extern void func_020b278c(void *self, s32 a, s32 b, u32 c, u32 d);
extern void *func_020b1888(void *a, s32 b);
extern void func_020afb64(void *a, u8 b);
extern void func_020b25c8(void *self);
extern void func_020b274c(void *self, s32 a);
extern s32 func_020b27f8(void *self, s32 a);

typedef struct {
    u8 pad0[0x24];
    u8 sub[0x47];
    u8 pad1[0x6b - 0x24 - 0x47];
    u8 f6b;
    u8 pad2[0x70 - 0x6c];
    u32 f70;
    u8 pad3[0x78 - 0x74];
    u32 f0 : 2;
    u32 bit2 : 1;
    u8 pad4[0x7c - 0x7c];
    s8 f7c;
    s8 f7d;
} T;

s32 func_ov004_02136420(T *self, s32 *msg)
{
    switch (*msg) {
    case 1: {
        u8 *r;
        u32 arg = *(u32 *)(data_ov004_0213e0c8[2] + 0x24);
        if (self == 0) {
            r = 0;
        } else {
            r = func_020b1084(self->sub, arg, 1, self);
        }
        func_020b278c(self, *(s16 *)(r + 4), *(s16 *)(r + 6), *(u16 *)(r + 8), *(u16 *)(r + 0xa));
        self->f7d = 0;
        self->f7c = 0;
        func_020afb64(func_020b1888(self->sub, 0), 1);
        func_020afb64(func_020b1888(self->sub, 7), 0);
        if (self != 0) self->f70 = 0x29cc;
        if (self != 0) self->f6b = 1;
        func_020b25c8(self);
        func_020b274c(self, 0);
        break;
    }
    case 8:
        if (self->bit2) {
            if (self->f7c < 0x18) self->f7c = self->f7c + 1;
            if (self->f7c >= 0x18) {
                self->f7c = 0;
                self->f7d = self->f7d ^ 1;
            }
            { s8 fl; void *o = func_020b1888(self->sub, 0); switch (self->f7d) { default: fl = 0; break; case 0: fl = 1; }
            func_020afb64(o, fl); }
            func_020afb64(func_020b1888(self->sub, 7), self->f7d != 0);
        }
        break;
    default:
        return func_020b27f8(self, 0);
    }
    return 0;
}
