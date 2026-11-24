#include "types.h"

typedef struct { u16 h[8]; } T16;
typedef struct { u8 pad[0x24]; u8 sub24[0x20]; } Obj;
typedef struct { u8 pad[4]; s16 s4; s16 s6; u16 h8; u16 ha; } P;

extern u8 *data_ov005_02138dc0;
extern T16 data_ov005_02138d06;

extern P *func_020b1084(void *, u32, u32, void *);
extern void *func_020b1888(void *, u32);
extern void func_020afc78(void *, u32, u32);
extern void func_020b278c(void *, s32, s32, u32, u32);
extern void func_020b2574(void *, void *);
extern void func_020b25c8(void *);
extern s32 Stub_ReturnZero(void *, u32);

s32 func_ov005_021343f4(Obj *o, s32 *msg)
{
    T16 t;
    P *p;

    switch (msg[0]) {
    case 1: {
        u32 x = *(u32 *)(data_ov005_02138dc0 + 0x38);
        if (o != 0) {
            p = func_020b1084(o->sub24, x, 2, o);
        } else {
            p = 0;
        }
        func_020b278c(o, p->s4, p->s6, p->h8, p->ha);
        t = data_ov005_02138d06;
        func_020b2574(o, &t);
        func_020b25c8(o);
        break;
    }
    case 8:
        func_020afc78(func_020b1888(o->sub24, 2), 0, *(u32 *)(data_ov005_02138dc0 + 0x158));
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
