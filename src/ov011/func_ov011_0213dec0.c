#include "types.h"

typedef struct {
    u8 pad0[0x6c];
    u32 *w6c;
    u32 *w70;
    u32 *w74;
    u8 pad78[0xcc - 0x78];
    void *wcc;
} Self;

extern s32 func_0208ac10(void);
extern void *func_02053ae0(void *, s32);
extern u32 func_020b4e18(u32, s32);
extern void func_0205668c(void *, void *);
extern void func_020566b0(void *, void *);

#pragma opt_lifetimes off
static inline BOOL chk(u32 r, s32 n, u32 m) {
    return (func_020b4e18(r, n) & m) != 0;
}

static inline BOOL chk4(u32 r) {
    return func_020b4e18(r, 4) != 0;
}

void func_ov011_0213dec0(Self *self) {
    void *b;
    void *a;
    u32 r7;
    void *c;
    r7 = *self->w6c;
    if ((s32)self->wcc == -1) return;
    switch (func_0208ac10()) {
    case 0:
        a = func_02053ae0(self->wcc, 3);
        b = func_02053ae0(self->wcc, 5);
        c = func_02053ae0(self->wcc, 6);
        if (chk(r7, 8, 0x200)) {
            func_0205668c(self->wcc, a);
            func_0205668c(self->wcc, b);
            func_0205668c(self->wcc, c);
        } else {
            func_020566b0(self->wcc, a);
            func_020566b0(self->wcc, b);
            func_020566b0(self->wcc, c);
        }
        a = func_02053ae0(self->wcc, 8);
        if (chk4(r7)) {
            func_0205668c(self->wcc, a);
        } else {
            func_020566b0(self->wcc, a);
        }
        return;
    case 4:
        a = func_02053ae0(self->wcc, 3);
        b = func_02053ae0(self->wcc, 5);
        c = func_02053ae0(self->wcc, 6);
        if (chk(r7, 8, 0x200)) {
            func_0205668c(self->wcc, a);
            func_0205668c(self->wcc, b);
            func_0205668c(self->wcc, c);
        } else {
            func_020566b0(self->wcc, a);
            func_020566b0(self->wcc, b);
            func_020566b0(self->wcc, c);
        }
        return;
    case 1:
        a = func_02053ae0(self->wcc, 0xb);
        if (chk4(r7)) {
            func_0205668c(self->wcc, a);
        } else {
            func_020566b0(self->wcc, a);
        }
        return;
    case 2:
        a = func_02053ae0(self->wcc, 0xc);
        b = func_02053ae0(self->wcc, 0xb);
        if (self->w6c == self->w74) {
            func_0205668c(self->wcc, a);
            if (chk4(r7)) {
                func_0205668c(self->wcc, b);
            } else {
                func_020566b0(self->wcc, b);
            }
            return;
        }
        if (chk4(r7)) {
            func_0205668c(self->wcc, a);
        } else {
            func_020566b0(self->wcc, a);
        }
        func_0205668c(self->wcc, b);
        return;
    }
}
