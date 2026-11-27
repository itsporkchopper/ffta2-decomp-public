#include "types.h"

typedef struct {
    u8 pad0[0x80];
    s32 f80_0 : 1;
    u32 f80_rest : 31;
    u8 f84;
    u8 f85;
    u8 pad86[2];
    u8 f88;
    u8 f89;
    u8 pad8a[0xec - 0x8a];
    u8 *fec;
    u8 *ff0;
    u8 padf4[4];
    void *ff8;
} O;

extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 Touch_GetFlags(void);
extern u32 UiTextPanel_GetTouchStateById(u32);
extern u32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_FindAt(void *, u32, u32, u32);
extern void Touch_SuppressRelease(void);
extern void MenuWidget_SetCompositeListElementsVisible(u32);
extern u32 MenuWidget_ResolveCompositeInputAction(void *, u32);
extern void MenuWidget_CreateCompositeChoiceWindow(void *, u32);
extern u32 MenuWidget_GetCompositePageView(u32, u32);
extern void MenuWidget_SetContentListView(void *, u32);
extern void MenuWidget_UpdateNumberRowImage(void *, u32);
extern void Sound_PlayMenuEffect(u32);
extern void MenuWidget_HandleListScrollInput(void *);

void MenuWidget_HandleCompositeMenuInput(O *o)
{
    u32 b;
    u32 t;
    u32 res;
    u32 changed;
    u32 a;
    u8 *p;
    u8 v[4];
    a = Pad_GetPressed();
    b = Pad_GetRepeat();
    t = Touch_GetFlags();
    res = 0x13;
    changed = 0;
    if (!o->f80_0) {
        return;
    }
    if (o->ff8 != 0 || o->f85 != 0) {
        return;
    }
    p = o->fec;
    if (p != 0 && (t & 2)) {
        if (UiTextPanel_GetTouchStateById(p[0x1d5]) == 3) {
            a = 2;
        } else if (Touch_GetPos(&v[3], &v[2]) != 0) {
            if (HitRects_FindAt(p + 0x8c, v[3], v[2], 1) >= 0) {
                a = 1;
            }
        }
    }
    p = o->ff0;
    if (p != 0 && (t & 0xc)) {
        if (Touch_GetPos(&v[1], &v[0]) != 0) {
            if (HitRects_FindAt(p + 0x88, v[1], v[0], 8) >= 0) {
                if (t & 4) {
                    a = 0x10;
                    b = a;
                } else {
                    b = 0x10;
                }
                Touch_SuppressRelease();
            }
        }
    }
    if (a & 3) {
        t = a & 1;
        if (t) {
            MenuWidget_SetCompositeListElementsVisible(0);
        }
        res = MenuWidget_ResolveCompositeInputAction(o, t != 0);
    }
    switch (res) {
    case 0x11:
        o->f85 = 3;
        return;
    case 0x12:
        o->f85 = 2;
        return;
    default:
        MenuWidget_CreateCompositeChoiceWindow(o, res);
        return;
    case 0x13: {
        u32 n = o->f89;
        if (n >= 2) {
            if (b & 0x20) {
                if (o->f88 != 0) {
                    o->f88 = o->f88 - 1;
                    changed = 1;
                } else if (a & 0x20) {
                    o->f88 = n - 1;
                    changed = 1;
                }
            } else if (b & 0x10) {
                if (o->f88 < (s32)(n - 1)) {
                    o->f88 = o->f88 + 1;
                    changed = 1;
                } else if (a & 0x10) {
                    o->f88 = 0;
                    changed = 1;
                }
            }
            if (changed) {
                if (o->fec != 0) {
                    MenuWidget_SetContentListView(o->fec, MenuWidget_GetCompositePageView(o->f84, o->f88));
                }
                if (o->ff0 != 0) {
                    MenuWidget_UpdateNumberRowImage(o->ff0, o->f88);
                }
                Sound_PlayMenuEffect(8);
            }
        }
        if (changed) {
            return;
        }
        if (o->fec == 0) {
            return;
        }
        MenuWidget_HandleListScrollInput(o->fec);
        return;
    }
    }
}
