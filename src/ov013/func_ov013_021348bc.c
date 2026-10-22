#include "types.h"

typedef struct { s16 f0; u8 p[0xa]; void (*cb)(s32); } Self;
extern s8 data_02129a6b;
extern s8 data_ov013_0213d18f;
extern s8 data_ov013_0213d18e;
extern void func_ov013_02134100(void);
extern void func_0201ee98(s32 a);
extern void func_0208a3f0(void);
extern void func_ov013_021346fc(void *a);
extern void func_0201eb88(s32 a);
extern u32 func_0201db30(s32 a, void *b, s32 c, s32 d);
extern void func_0201dcb8(u32 a);
extern void func_ov013_0213480c(void *a);
extern void func_0208a3ec(void);
extern void func_0201ee78(s32 a);

s32 func_ov013_021348bc(Self *self)
{
    s8 *p;
    u32 h;
    s32 r;
    s32 v;

    func_0201ee98(1);
    func_0208a3f0();
    func_ov013_021346fc(self);
    p = &data_02129a6b;
    r = -1;
    for (;;) {
        v = *p;
        if (v != 0) break;
        func_0201eb88(0);
        self->cb(1);
    }
    switch (v) {
    case 1:
        data_ov013_0213d18f = 0;
        h = func_0201db30(6, func_ov013_02134100, 0x4000, self->f0);
        for (;;) {
            if (data_ov013_0213d18f != 0) break;
            self->cb(1);
        }
        func_0201dcb8(h);
        switch (data_ov013_0213d18e) {
        case 0: break;
        case 1: r = 1; break;
        case 2: r = 2; break;
        case 3: r = -2; break;
        case 5: r = -4; break;
        case 4: r = -6; break;
        case 6: r = -5; break;
        case 7: r = -3; break;
        }
        break;
    case 2:
        r = 2;
        break;
    }
    func_ov013_0213480c(self);
    func_0208a3ec();
    func_0201ee78(1);
    return r;
}
