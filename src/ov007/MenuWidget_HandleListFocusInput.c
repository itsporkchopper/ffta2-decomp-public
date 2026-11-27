#include "types.h"
typedef struct {
    u8 pad[0x8c];
    u32 f8c;
    u8 pad2[0xc4 - 0x90];
    u32 fc4;
} W;
typedef struct {
    u8 pad[0x84];
    u8 f84;
    u8 f85;
    u8 pad2[0x2ec - 0x86];
    u32 f0 : 1;
    u32 f1 : 1;
    s32 f2 : 1;
    u32 f3 : 1;
    u32 f4 : 1;
    s32 f5 : 1;
    u32 f6 : 1;
    u8 pad3[0x309 - 0x2f0];
    u8 f309;
    u8 pad4[0x3f0 - 0x30a];
    u8 *p3f0;
    u8 *p3f4;
    u8 *p3f8;
    u8 *p3fc;
} S;
typedef struct {
    u8 pad[0x9e];
    s16 f9e;
    u8 pad2[2];
    s16 fa2;
    s16 fa4;
    s16 fa6;
    s16 fa8;
} V;
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 Pad_GetHeld(void);
extern u32 Touch_GetFlags(void);
extern u32 Touch_GetPos(u8 *a, u8 *b);
extern s32 HitRects_FindAt(void *a, u32 b, u32 c, u32 d);
extern u32 HitRects_HasOtherHitAt(void *a, u32 b, u32 c);
extern void UiObj_SendControlEvent(void *a, u32 b, u32 c);
extern void UiList_SetScrollAndSelection(void *a, u32 b, u32 c, u32 d);
extern void MenuWidget_SetAttachedTextRowVisibility(void *a, u32 b);
extern void Sound_PlayMenuEffect(u32 a);
extern void UiList_HandleInput(void *a, u32 b, u32 c, u32 d, u32 e);

void MenuWidget_HandleListFocusInput(S *a) {
    u32 r4, r5, r6, r7;
    u8 *r8;
    s32 r2;
    s32 v;
    u8 x5, x4;
    if (a == 0) {
        return;
    }
    if (a->f84 != 1) {
        return;
    }
    r4 = Pad_GetPressed();
    r5 = Pad_GetRepeat();
    r6 = Touch_GetFlags();
    if (a->p3f0 == 0) {
        return;
    }
    r8 = a->p3fc;
    if (r8 != 0) {
        r7 = 0;
        if (a->f2) {
            if (r6 != 0 && Touch_GetPos(&x5, &x4) != 0) {
                if (r6 & 5) {
                    r2 = HitRects_FindAt(((W *)a->p3f0)->f8c, x5, x4, 1);
                    if (r2 != -1) {
                        r7 = 1;
                        ((W *)a->p3f0)->fc4 |= 0x100;
                        goto L164;
                    }
                } else if (r6 & 2) {
                    if (HitRects_HasOtherHitAt(r8 + 0x84, x5, x4) == 0) {
                        if (HitRects_FindAt(r8 + 0x84, x5, x4, 8) != -1) {
                            if (!a->f5) {
                                r4 = 1;
                            }
                        }
                    }
                    a->f5 = 0;
                }
            }
            if (r4 & 1) {
                a->f5 = 0;
                a->f85 = 1;
                return;
            }
            r2 = 0;
            if (r4 & 2) {
                a->f5 = 0;
                UiObj_SendControlEvent(a, 0x8002, r2);
                return;
            }
            if (r5 & 0x40) {
                r7 = 1;
                r2 = a->f309 - 1;
            } else if (r4 & 0x80) {
                r7 = 1;
            }
        L164:
            if (r7) {
                a->f4 = 0;
                UiList_SetScrollAndSelection(a->p3f0, 0, r2, 1);
            }
        } else {
            if (r6 != 0 && Touch_GetPos(&x5, &x4) != 0) {
                if (HitRects_FindAt(r8 + 0x84, x5, x4, 8) != -1) {
                    r7 = 1;
                }
                if (r6 & 2) {
                    a->f5 = 0;
                }
            }
            if (a->p3f0 == 0) {
                v = 0;
            } else {
                V *w = (V *)a->p3f0;
                v = w->f9e * (w->fa6 + w->fa4) + (w->fa8 + w->fa2);
            }
            if (v == 0) {
                if (r4 & 0x40) {
                    r7 = 1;
                }
            }
            if (v == a->f309 - 1) {
                if (r5 & 0x80) {
                    r7 = 1;
                }
            }
            if (r7) {
                a->f85 = 6;
            }
        }
        if (r7) {
            a->f5 = 1;
            MenuWidget_SetAttachedTextRowVisibility(a, a->f2 == 0);
            Sound_PlayMenuEffect(8);
            return;
        }
    }
    r7 = (u32)a->p3f0;
    r6 = Pad_GetPressed();
    r5 = Pad_GetRepeat();
    r4 = Pad_GetHeld();
    UiList_HandleInput((void *)r7, r6, r5, r4, Touch_GetFlags());
}
