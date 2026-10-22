#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u8 pad0[0x6e];
    u8 b6e;
    u8 b6f;
} P;

typedef struct {
    u8 pad0[8];
    P *arr[1];
    u8 pad0c[0x6c - 0xc];
    P *p6c;
    u8 pad70[0x608 - 0x70];
    s8 cnt;
} Self;

extern u32 func_0201ead8(void);
extern u32 func_020ca450(void);
extern s32 func_020ca3f8(u8 *, u8 *);
extern s32 func_020e0cc0(s32);
extern s32 func_020ca90c(s32, s32, s32);
extern void func_020a0708(s16 *, s16 *);
extern void func_020a2ae8(s32);
extern void func_ov011_02142b48(P *, s32);
extern void func_ov011_02142af8(P *);
extern void func_020a0798(s32);
extern void func_020a06e4(s32, s32);
extern void func_020a2b54(s32);
extern void func_ov011_02140904(Self *);
extern void func_020a06a0(s16 *, s32, s16 *);

s32 func_ov011_02140ab4(Self *self) {
    P *r4 = self->p6c;
    u32 r5 = func_0201ead8();
    u32 f = func_020ca450();
    P *q;
    s32 i;
    s32 k;
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
    s32 t;
    s16 s8;
    s16 s6;
    s16 s4;
    s16 s2;
    u8 b[2];
    if (r4 == 0) {
        return 2;
    }
    if (f & 2) {
        if (func_020ca3f8(&b[1], &b[0]) != 0) {
            if (func_020e0cc0(0x26) == 3) {
                r5 = 2;
            } else if (func_020ca90c(0, b[1], b[0]) == 0) {
                func_020a0708(&s4, &s2);
                left = s4 - 0x10;
                top = s2 - 8;
                right = left + 0x20;
                bottom = top + 0x10;
                if (b[1] < left || b[1] > right) {
                    t = 0;
                } else if (b[0] < top || b[0] > bottom) {
                    t = 0;
                } else {
                    t = 1;
                }
                if (t != 0) {
                    r5 = 1;
                }
            }
        }
    }
    if (r5 & 2) {
        func_020a2ae8(4);
        func_ov011_02142b48(r4, 0x1f);
        i = 0;
        goto c1;
    b1:
        q = self->arr[i];
        q->b6e = i % 6;
        q->b6f = (i / 6) * 2 + 2;
        func_ov011_02142af8(q);
        i++;
    c1:
        if (i < self->cnt) goto b1;
        func_020a0798(4);
        func_020a06e4(self->p6c->b6e, self->p6c->b6f);
        return 2;
    } else if (r5 & 1) {
        func_ov011_02142b48(r4, 0x1f);
        func_020a2b54(3);
        func_ov011_02140904(self);
        return 1;
    } else {
        P *q;
        func_020a06a0(&s8, 0, &s6);
        r4->b6e = s8;
        r4->b6f = s6;
        func_ov011_02142af8(r4);
        func_ov011_02142b48(r4, 0x10);
        k = 0;
        i = k;
        goto c2;
    b2:
        q = self->arr[i];
        if (q == r4) {
            i++;
            goto c2;
        }
        {
            u8 row = k % 6;
            u8 col = (k / 6) * 2 + 2;
            k++;
            if (s8 == row && s6 == col) goto c2;
            q->b6e = row;
            q->b6f = col;
        }
        func_ov011_02142af8(q);
        i++;
    c2:
        if (i < self->cnt) goto b2;
        return 0;
    }
}
