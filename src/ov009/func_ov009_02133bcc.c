#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;

typedef struct {
    u32 w0;
    u8 pad4[0x24];
} E;

typedef struct {
    u8 pad0[0x80];
    u8 o80[4];
} O;

typedef struct {
    u8 pad0[4];
    O *w4;
    u8 pad8[0x20 - 8];
    s32 w20;
    u8 pad24[0x1ec - 0x24];
    E e[1];
} G;

extern G *data_ov009_02134e6c;

extern void Pad_ClearPressed(void);
extern void HitRects_Register(void *a);
extern u32 Pad_GetPressed(void);
extern u32 func_020ca450(void);
extern s32 Touch_GetPos(u8 *a, u8 *b);
extern s32 HitRects_FindAt(void *a, u32 b, u32 c, u32 d);
extern s32 func_020ca90c(void *a, u32 b, u32 c);
extern void func_020a2ae8(s32 a);
extern s32 func_020e0cc0(s32 a);
extern void func_0210ceb4(s32 a);
extern void HitRects_Unregister(void *a);

#pragma opt_propagation off
s32 func_ov009_02133bcc(C *c, s32 mode, s32 sel)
{
    s32 prev = sel;
    O *o = data_ov009_02134e6c->w4;
    u32 keys;
    u32 t;
    s32 r;
    s32 q;
    u8 bx[2];

    data_ov009_02134e6c->w20 = prev;
    Pad_ClearPressed();
    HitRects_Register(o->o80);
    for (;;) {
        keys = Pad_GetPressed();
        t = func_020ca450();
        if (t != 0 && Touch_GetPos(&bx[1], &bx[0])) {
            if (t & 1) {
                r = HitRects_FindAt(o->o80, bx[1], bx[0], 1);
                q = func_020ca90c(o->o80, bx[1], bx[0]);
                if (r != -1 && q == 0) {
                    sel = r;
                }
                if (data_ov009_02134e6c->w20 != sel) {
                    prev = -1;
                    keys = 0;
                    func_020a2ae8(8);
                }
            } else if (t & 2) {
                r = HitRects_FindAt(o->o80, bx[1], bx[0], 1);
                if (func_020e0cc0(1) == 3) {
                    keys = 2;
                } else if (r != -1 && r != prev) {
                    sel = r;
                    prev = r;
                    keys = 0;
                } else if (r != -1) {
                    keys = 1;
                }
            }
        }
        if (keys & 0x40) {
            sel--;
            if (sel < 0) sel = 1;
            func_020a2ae8(8);
        }
        if (keys & 0x80) {
            sel++;
            if (sel > 1) sel = 0;
            func_020a2ae8(8);
        }
        data_ov009_02134e6c->w20 = sel;
        if (keys & 1) {
            if (mode == 1) break;
            if (data_ov009_02134e6c->e[sel].w0 != 0) {
                func_020a2ae8(1);
                break;
            }
            func_020a2ae8(0xa);
        }
        if (keys & 2) {
            sel = -1;
            func_020a2ae8(4);
            func_0210ceb4(3);
            break;
        }
        c->cb(1);
    }
    HitRects_Unregister(o->o80);
    return sel;
}

#pragma opt_propagation reset
