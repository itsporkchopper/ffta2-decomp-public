#include "types.h"

typedef struct { u8 pad[8]; u32 lo : 8; u32 mid : 14; u32 b : 1; } Q;
typedef struct { u8 pad[0x85]; u8 f85; u8 f86; u8 pad2[0x3]; u16 f8a; u8 pad3[0x8]; s32 f94; s32 b0 : 1; s32 b1 : 1; } O;
typedef struct { u16 a[8]; } Row;

extern Row (data_ov012_02137496)[];
extern Q *func_020b1888(u8 *, s32);
extern void func_020b020c(Q *, u32, s32);
extern void func_020850f8(u32, u8 *, u8 *);

static inline s32 eqf(O *s, s32 v) {
    if (s->b0 == 0 && v == s->f94) return 1;
    return 0;
}
static inline s32 nef(O *s, s32 v) {
    if (s->b0 != 0 || v != s->f94) return 1;
    return 0;
}
s32 func_ov012_0213456c(O *self, u8 *obj, s32 unused, s32 val) {
    s32 f, g;
    Q *q;
    u32 sum;
    f = nef(self, val);
    q = func_020b1888(obj, 1);
    ((volatile Q *)q)->b = f;
    g = eqf(self, val);
    q = func_020b1888(obj, 2);
    q->b = g;
    q = func_020b1888(obj, 3);
    sum = (u16)((u32)val + data_ov012_02137496[self->f85].a[self->f86]);
    if (self->b1 != 0) {
        func_020b020c(q, sum, 0);
        if (val == self->f8a - 1) self->b1 = 0;
    } else {
        func_020850f8(sum, (u8 *)q + 0x20, (u8 *)q + 0x1c);
    }
    return 1;
}
