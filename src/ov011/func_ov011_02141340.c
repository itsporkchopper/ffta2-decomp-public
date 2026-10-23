#include "types.h"

typedef struct {
    u8 pad0[0x6c];
    void **p;
} Self;

typedef struct {
    u8 pad0[0x50];
    u16 h50;
} Obj;

extern void func_02009594(void *, u32, u32);
extern void func_02009650(void *, void *, u32);
extern s32 func_020b4e18(void *, s32);
extern s32 func_020bae78(void *, s32);
extern u16 func_ov011_0214107c(void *, u16 *, s32, s32, s32);

#pragma opt_lifetimes off
s32 func_ov011_02141340(Self *self, u16 *out) {
    Obj *o;
    s32 r;
    u16 v;
    u16 buf[5];
    s32 i, k;

    r = 0;
    o = (Obj *)*self->p;
    func_02009594(out, r, 10);
    func_02009594(buf, r, 10);
    v = func_020b4e18(o, 0x29);
    if (v != 0) {
        if (func_020bae78(o, v) == 0) o->h50 = 0;
    }
    buf[0] = func_ov011_0214107c(o, buf, 0, 2, 0);
    if (buf[0] != 0) buf[1] = func_ov011_0214107c(o, buf, 0, 2, 1);
    if (buf[1] == 0) buf[1] = func_ov011_0214107c(o, buf, 5, 5, 1);
    buf[2] = func_ov011_0214107c(o, buf, 3, 3, 2);
    buf[3] = func_ov011_0214107c(o, buf, 4, 4, 3);
    k = 0; i = k;
    goto c1;
b1:
    if (buf[i] != 0) {
        out[k] = buf[i];
        k++;
    }
    i++;
c1:
    if (i < 5) goto b1;
    o->h50 = v;
    func_02009650((void *)func_020b4e18(o, 0x25), buf, 10);
    i = 0;
    goto c2;
b2:
    if (buf[i] != out[i]) r = 1;
    i++;
c2:
    if (i < 5) goto b2;
    return r;
}
