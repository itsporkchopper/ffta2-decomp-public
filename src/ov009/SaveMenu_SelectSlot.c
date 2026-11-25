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

extern G *gSaveMenu;

extern void Pad_ClearPressed(void);
extern void HitRects_Register(void *a);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *a, u8 *b);
extern s32 HitRects_FindAt(void *a, u32 b, u32 c, u32 d);
extern s32 HitRects_HasOtherHitAt(void *a, u32 b, u32 c);
extern void Sound_PlayMenuEffect(s32 a);
extern s32 UiTextPanel_GetTouchStateById(s32 a);
extern void func_0210ceb4(s32 a);
extern void HitRects_Unregister(void *a);

#pragma opt_propagation off
s32 SaveMenu_SelectSlot(C *c, s32 mode, s32 sel)
{
    s32 prev = sel;
    O *o = gSaveMenu->w4;
    u32 keys;
    u32 t;
    s32 r;
    s32 q;
    u8 bx[2];

    gSaveMenu->w20 = prev;
    Pad_ClearPressed();
    HitRects_Register(o->o80);
    for (;;) {
        keys = Pad_GetPressed();
        t = Touch_GetFlags();
        if (t != 0 && Touch_GetPos(&bx[1], &bx[0])) {
            if (t & 1) {
                r = HitRects_FindAt(o->o80, bx[1], bx[0], 1);
                q = HitRects_HasOtherHitAt(o->o80, bx[1], bx[0]);
                if (r != -1 && q == 0) {
                    sel = r;
                }
                if (gSaveMenu->w20 != sel) {
                    prev = -1;
                    keys = 0;
                    Sound_PlayMenuEffect(8);
                }
            } else if (t & 2) {
                r = HitRects_FindAt(o->o80, bx[1], bx[0], 1);
                if (UiTextPanel_GetTouchStateById(1) == 3) {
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
            Sound_PlayMenuEffect(8);
        }
        if (keys & 0x80) {
            sel++;
            if (sel > 1) sel = 0;
            Sound_PlayMenuEffect(8);
        }
        gSaveMenu->w20 = sel;
        if (keys & 1) {
            if (mode == 1) break;
            if (gSaveMenu->e[sel].w0 != 0) {
                Sound_PlayMenuEffect(1);
                break;
            }
            Sound_PlayMenuEffect(0xa);
        }
        if (keys & 2) {
            sel = -1;
            Sound_PlayMenuEffect(4);
            func_0210ceb4(3);
            break;
        }
        c->cb(1);
    }
    HitRects_Unregister(o->o80);
    return sel;
}

#pragma opt_propagation reset
