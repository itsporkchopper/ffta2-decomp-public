#include "types.h"

typedef struct {
    u32 w0;
    u8 pad4[0x6a];
    u8 b6e;
    u8 b6f;
} Item;

typedef struct {
    u8 pad0[4];
    Item *w4;
    Item *item[0x19];
    Item *w6c;
    Item *w70;
    Item *w74;
    u8 pad78[0x607 - 0x78];
    s8 n7;
    s8 n8;
    s8 cur;
    u8 pad60a[0x620 - 0x60a];
    u32 pad_0 : 4;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} Self;

extern u32 func_0208abd0(void);
extern u32 func_020bb9e0(u32, u32, u32 *, u32);
extern void *func_0201f134(s32, s32, s32, s32);
extern void func_02009594(void *, s32, s32);
extern u32 func_020b4e18(u32, s32);
extern u8 func_020b5424(u32, s32);
extern void func_0208a780(void *, void *, s32, s32, s32 (*)(void *, void *));
extern s32 func_ov011_0213d448(void *, void *);

static inline void *alloc(s32 sz) {
    s32 ge = sz >= 0;
    s32 a = sz;
    if (a < 0) {
        a = -a;
    }
    return func_0201f134(5, a, 2, ge);
}

static inline BOOL chk(u32 r, s32 n, u32 m) {
    return (func_020b4e18(r, n) & m) != 0;
}

void func_ov011_0213ec38(Self *self) {
    u32 list[0x18];
    u32 C[12];
    u32 B[12];
    u32 A[12];
    u32 stk[25];
    u32 cur;
    s32 a, b, c;
    s32 i, j, k;
    Item *p;

    cur = func_0208abd0();
    self->f4 = 1;
    self->f5 = 1;
    self->f6 = 1;
    self->n7 = func_020bb9e0(5, 0, list, 0x18);
    self->n8 = self->n7;
    self->w4 = alloc(0x70 * self->n7);
    func_02009594(self->w4, 0, (s8)self->n7 * 0x70);
    func_02009594(A, 0, 0x90);
    i = b = c = a = 0;
    goto cond;
body:
    {
        u32 v = list[i];
        s32 x = 0;
        s32 y = 0;
        if (chk(v, 8, 1) ? 1 : y) {
        } else if (!chk(v, 8, 4)) {
            y = 1;
        }
        if (y) {
            if (!chk(v, 8, 0x20)) {
                x = 1;
            }
        }
        if (x) {
            A[a++] = list[i];
        } else if (chk(list[i], 8, 1)) {
            B[b++] = list[i];
        } else if (chk(list[i], 8, 4)) {
            C[c++] = list[i];
        }
    }
    i++;
cond:
    if (i < self->n7) goto body;
    if (a > 1) func_0208a780(stk, A, 4, a, func_ov011_0213d448);
    if (b > 1) func_0208a780(stk, B, 4, b, func_ov011_0213d448);
    if (c > 1) func_0208a780(stk, C, 4, c, func_ov011_0213d448);
    func_02009594(list, 0, 0x60);
    k = 0;
    j = 0;
    if (chk(cur, 8, 1)) {
        for (; j < b; j++) list[k++] = B[j];
        for (j = 0; j < a; j++) list[k++] = A[j];
        for (j = 0; j < c; j++) list[k++] = C[j];
    } else if (chk(cur, 8, 4)) {
        for (; j < c; j++) list[k++] = C[j];
        for (j = 0; j < a; j++) list[k++] = A[j];
        for (j = 0; j < b; j++) list[k++] = B[j];
    } else {
        for (; j < a; j++) list[k++] = A[j];
        for (j = 0; j < c; j++) list[k++] = C[j];
        for (j = 0; j < b; j++) list[k++] = B[j];
    }
    p = self->w4;
    for (i = 0; i < self->n7; i++, p++) {
        self->item[i] = p;
        p->w0 = list[i];
        p->b6e = func_020b5424(p->w0, 0x2e);
        p->b6f = func_020b5424(p->w0, 0x2f);
        if (cur == list[i]) {
            self->w70 = p;
            self->w6c = p;
            self->cur = i;
        }
    }
    self->w74 = 0;
}
