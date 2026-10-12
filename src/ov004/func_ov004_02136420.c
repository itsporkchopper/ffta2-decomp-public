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
    u8 pad[0x78];
    u32 f0 : 2;
    u32 bit2 : 1;
} Fl;

s32 func_ov004_02136420(u8 *self, s32 *msg)
{
    switch (*msg) {
    case 1: {
        u8 *r;
        u32 arg = *(u32 *)(data_ov004_0213e0c8[2] + 0x24);
        u8 *q = self;
        if (q == 0) {
            r = 0;
        } else {
            r = q;
            r = func_020b1084(self + 0x24, arg, 1, self);
        }
        func_020b278c(self, *(s16 *)(r + 4), *(s16 *)(r + 6), *(u16 *)(r + 8), *(u16 *)(r + 0xa));
        self[0x7d] = 0;
        self[0x7c] = 0;
        func_020afb64(func_020b1888(self + 0x24, 0), 1);
        func_020afb64(func_020b1888(self + 0x24, 7), 0);
        if (self != 0) *(u32 *)(self + 0x70) = 0x29cc;
        if (self != 0) self[0x6b] = 1;
        func_020b25c8(self);
        func_020b274c(self, 0);
        break;
    }
    case 8:
        if (((Fl *)self)->bit2) {
            if (*(s8 *)(self + 0x7c) < 0x18) self[0x7c] = *(s8 *)(self + 0x7c) + 1;
            if (*(s8 *)(self + 0x7c) >= 0x18) {
                self[0x7c] = 0;
                self[0x7d] = *(s8 *)(self + 0x7d) ^ 1;
            }
            { u8 f; void *o = func_020b1888(self + 0x24, 0); if (*(s8 *)(self + 0x7d) != 0) f = 0; else f = 1; func_020afb64(o, f); }
            func_020afb64(func_020b1888(self + 0x24, 7), *(s8 *)(self + 0x7d) != 0);
        }
        break;
    default:
        return func_020b27f8(self, 0);
    }
    return 0;
}
