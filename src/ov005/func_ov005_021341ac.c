#include "types.h"

typedef struct { u16 h[8]; } T16;
typedef struct { u8 pad[0x24]; u8 sub24[0x20]; } Obj;
typedef struct { u8 pad[4]; s16 s4; s16 s6; u16 h8; u16 ha; } P;

extern u8 *data_ov005_02138dc0;
extern T16 data_ov005_02138ce6;

extern u8 *func_020e89a0(void);
extern P *func_020b1084(void *, u32, u32, void *);
extern void *func_020b1888(void *, u32);
extern void func_020b020c(void *, u16, u32);
extern void func_020b278c(void *, s32, s32, u32, u32);
extern void func_020b2574(void *, void *);
extern void func_020b25c8(void *);
extern void func_020b0c04(void *, u32);
extern void func_020b0dd4(void *, u32, void *, u32);
extern void func_020b0b7c(void *, u32);
extern s32 Stub_ReturnZero(void *, u32);

s32 func_ov005_021341ac(Obj *o, s32 *msg)
{
    T16 t;
    P *p;
    u8 *q;
    void *w;
    u32 v;

    q = func_020e89a0();
    if (msg[0] == 1) {
        u32 x = *(u32 *)(data_ov005_02138dc0 + 0x38);
        if (o != 0) {
            p = func_020b1084(o->sub24, x, 0xa, o);
        } else {
            p = 0;
        }
        v = *(u16 *)(q + 0x5c + *(s32 *)(data_ov005_02138dc0 + 0x3e8) * 2) + 0x2af8;
        w = func_020b1888(o->sub24, 5);
        func_020b020c(w, v, 0);
        func_020b278c(o, p->s4, p->s6, p->h8, p->ha);
        t = data_ov005_02138ce6;
        func_020b2574(o, &t);
        func_020b25c8(o);
        w = func_020b1888(o->sub24, 2);
        func_020b0c04(w, *(u32 *)(data_ov005_02138dc0 + 0x3fc));
        func_020b0dd4(w, 0, data_ov005_02138dc0 + 0x400, 0x80);
        func_020b0b7c(w, *(u32 *)(data_ov005_02138dc0 + 0x480));
    } else {
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
