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
extern u32 Unit_GetProperty(u32, s32);
extern void Obj_DisableChoiceById(void *, void *);
extern void func_020566b0(void *, void *);

#pragma opt_lifetimes off
static inline BOOL chk(u32 r, s32 n, u32 m) {
    return (Unit_GetProperty(r, n) & m) != 0;
}

static inline BOOL chk4(u32 r) {
    return Unit_GetProperty(r, 4) != 0;
}

void func_ov011_0213dec0(Self *self) {
    u32 r7;
    void *b;
    void *c4;
    void *a;
    void *c3;
    void *c5;
    void *c;
    void *a2;
    void *c2;
    r7 = *self->w6c;
    if ((s32)self->wcc == -1) return;
    switch (func_0208ac10()) {
    case 0:
        c = func_02053ae0(self->wcc, 3);
        b = func_02053ae0(self->wcc, 5);
        c4 = func_02053ae0(self->wcc, 6);
        if (chk(r7, 8, 0x200)) {
            Obj_DisableChoiceById(self->wcc, c);
            Obj_DisableChoiceById(self->wcc, b);
            Obj_DisableChoiceById(self->wcc, c4);
        } else {
            func_020566b0(self->wcc, c);
            func_020566b0(self->wcc, b);
            func_020566b0(self->wcc, c4);
        }
        a = func_02053ae0(self->wcc, 8);
        if (chk4(r7)) {
            Obj_DisableChoiceById(self->wcc, a);
        } else {
            func_020566b0(self->wcc, a);
        }
        return;
    case 4:
        c3 = func_02053ae0(self->wcc, 3);
        c2 = func_02053ae0(self->wcc, 5);
        a2 = func_02053ae0(self->wcc, 6);
        if (chk(r7, 8, 0x200)) {
            Obj_DisableChoiceById(self->wcc, c3);
            Obj_DisableChoiceById(self->wcc, c2);
            Obj_DisableChoiceById(self->wcc, a2);
        } else {
            func_020566b0(self->wcc, c3);
            func_020566b0(self->wcc, c2);
            func_020566b0(self->wcc, a2);
        }
        return;
    case 1:
        c5 = func_02053ae0(self->wcc, 0xb);
        if (chk4(r7)) {
            Obj_DisableChoiceById(self->wcc, c5);
        } else {
            func_020566b0(self->wcc, c5);
        }
        return;
    case 2:
        c = func_02053ae0(self->wcc, 0xc);
        c2 = func_02053ae0(self->wcc, 0xb);
        if (self->w6c == self->w74) {
            Obj_DisableChoiceById(self->wcc, c);
            if (chk4(r7)) {
                Obj_DisableChoiceById(self->wcc, c2);
            } else {
                func_020566b0(self->wcc, c2);
            }
            return;
        }
        if (chk4(r7)) {
            Obj_DisableChoiceById(self->wcc, c);
        } else {
            func_020566b0(self->wcc, c);
        }
        Obj_DisableChoiceById(self->wcc, c2);
        return;
    }
}
