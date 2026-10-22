#include "types.h"

typedef struct {
    u8 pad0[4];
    u16 h4;
} Ent;

typedef struct {
    u8 pad0[0x4e];
    u16 h4e;
    u16 h50;
} Obj;

typedef struct {
    u8 pad0[0x208];
    s32 w208;
    u8 pad20c[0x218 - 0x20c];
    u8 *tab;
} Self;

typedef struct {
    u32 w0;
    u32 w4;
    s32 w8;
} Arg;

extern Obj *func_ov011_021345dc(Self *);
extern s32 func_020b4e18(void *, s32);
extern void func_020b8920(void *, u32);
extern s32 func_0208ac10(void);
extern void *func_020b1888(void *, s32);
extern u32 func_020850f8(u16, s32, s32);
extern void func_020b02dc(void *, u32, s32);
extern void func_02112360(void);
extern void func_020a2b54(s32);
extern void func_ov011_02134638(Self *);

void func_ov011_02137e28(Self *self, Arg *arg) {
    Obj *o = func_ov011_021345dc(self);
    Ent *e = (Ent *)(self->tab + 0x84 + arg->w8 * 12);
    u16 v = 0;
    void *p;
    switch (self->w208) {
    case 0x63:
        o->h4e = e->h4;
        v = func_020b4e18(o, 0x28);
        break;
    case 0x64:
        func_020b8920(o, e->h4);
        o->h50 = e->h4;
        v = func_020b4e18(o, 0x29);
        break;
    }
    if (func_0208ac10() == 3 || func_0208ac10() == 6 || func_0208ac10() == 1 || func_0208ac10() == 2) {
        p = func_020b1888((u8 *)self + 0x24, 0x15);
    } else {
        p = func_020b1888((u8 *)self + 0x24, 0x10);
    }
    func_020b02dc(p, func_020850f8(v + 0xbb8, 0, 0), 0);
    func_02112360();
    func_020a2b54(0);
    func_ov011_02134638(self);
}
