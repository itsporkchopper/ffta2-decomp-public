#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#include "types.h"
typedef struct {
    u32 p0[2];
    u32 pad : 22;
    u32 b22 : 1;
    u32 pad2 : 9;
    s16 f0c;
    s16 f0e;
} Ob;
typedef struct {
    u16 id;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 pad5[3];
    u32 f8;
} Ent;
typedef struct {
    u8 pad[0x9e];
    s16 f9e;
    u8 pad2[2];
    s16 fa2;
    s16 fa4;
    s16 fa6;
    s16 fa8;
} V;
typedef struct {
    u8 pad[0x1c];
    s16 f1c;
    s16 f1e;
} W1;
typedef struct {
    u8 pad[0x1c];
    s16 f1c;
    s16 f1e;
    u8 pad2[0x80 - 0x20];
    s32 f80 : 1;
    u8 f84;
    u8 pad3;
    u8 f86;
    u8 f87;
    u8 pad4[0x2ec - 0x88];
    u32 f0 : 1;
    s32 f1 : 1;
    s32 f2 : 1;
    u32 f3 : 1;
    u32 f4 : 1;
    u32 f5 : 1;
    s32 f6 : 1;
    u8 pad5[0x309 - 0x2f0];
    u8 f309;
    u8 pad6[0x30c - 0x30a];
    s16 f30c;
    s16 f30e;
    u16 f310;
    u16 f312;
    Ent ents[1];
} S;
typedef struct {
    u8 pad[0x20];
    s16 f20;
    s16 f22;
    u16 f24;
} Q;
extern u16 data_ov007_021426ca[];
extern u8 data_ov007_02142970[];
extern Ob *UiElement_FindById(void *a, u32 b);
extern void UiElement_SetVisibleWithChildren(void *a, u8 b);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern void UiText_SetMessage(void *a, u32 b, u32 c);
extern void UiNumber_SetValue(void *a, u32 b, u32 c);
extern u32 func_020f5230(u32 a);
extern Q *UnitActor_GetRenderInstanceByUnit(u32 a);
extern u32 Msg_GetString(u32 a, u32 b, void *c);
extern u32 Text_GetSizeWithTerminator(u32 a);
extern void func_0204acf4(void *a, u32 b, u32 c);
extern void UiText_SetString(void *a, u32 b, u32 c);
extern void UiImage_SetTextureRectIndex(void *a, u32 b);

u32 MenuWidget_DrawUnitPreviewListRow(S *a, void *b, u32 c, s32 d) {
    Ob *sp4;
    Ob *sp0;
    u32 sp8;
    Ent *r4;
    Ob *r5;
    Ob *r6;
    Ob *r11;
    u32 r7;
    s32 i;
    if (!a->f1) {
        return 0;
    }
    if (a->f87 != 3) {
        return 0;
    }
    r4 = 0;
    if (d < a->f309) {
        r4 = (Ent *)((u8 *)a + 0x314 + d * 0x20);
    }
    sp4 = UiElement_FindById(b, 0x20);
    sp4->b22 = 0;
    r11 = UiElement_FindById(b, 0x21);
    r11->b22 = 0;
    r6 = UiElement_FindById(b, 0x17);
    { u32 v; switch (a->f6) { default: v = 0; break; case 0: v = 1; } r6->b22 = v; }
    sp0 = UiElement_FindById(b, 0);
    r7 = r4 ? 1 : 0;
    if (a->f6) {
        r7 = 0;
    }
    UiElement_SetVisibleWithChildren(sp0, r7);
    r7 = 0;
    r5 = UiElement_FindById(b, 0x13);
    sp0 = UiElement_FindById(b, 0x14);
    if (r4 != 0) {
        if (r4->f8 != 0) {
            r6->f0c = sp4->f0c;
            r6->f0e = sp4->f0e;
            UiText_SetMessage(r6, (u16)Unit_GetProperty(r4->f8, 9), r7);
            UiNumber_SetValue(sp0, r7, Unit_GetProperty(r4->f8, 0xe));
            r7 = 1;
        } else {
            r6->f0c = r11->f0c;
            r6->f0e = r11->f0e;
            if (func_020f5230(r4->id) != 0) {
                UiText_SetMessage(r6, 0x430f, r7);
            } else if (data_ov007_02142970[0] == 2) {
                UiText_SetMessage(r6, 0x42a3, r7);
            } else {
                r6->b22 = 0;
            }
        }
    }
    if (a->f6) {
        r7 = 0;
    }
    r5->b22 = r7;
    if (r7 == 0) {
        UiElement_SetVisibleWithChildren(sp0, r7);
    }
    if (r4 != 0 && ((u32 *)((u8 *)a + 0x394))[d] != 0) {
        Q *q = UnitActor_GetRenderInstanceByUnit(((u32 *)((u8 *)a + 0x394))[d]);
        W1 *w = *(W1 **)((u8 *)a + 0x3f0);
        s32 x = a->f30c + w->f1c;
        if (d % 2 == 0) x += 0xe;
        else x += 0x14;
        q->f20 = x;
        q->f22 = a->f30e + w->f1e + a->f312 * (d + 1) - 0x10;
        if (a->f80) {
            q->f24 = d;
        } else {
            q->f24 = 0;
        }
    }
    r5 = 0;
    if (r4 != 0 && a->f86 == 5) {
        if (func_020f5230(r4->id) == 0) {
            r5 = (Ob *)1;
        }
    }
    r7 = 0;
    r6 = UiElement_FindById(b, 0x18);
    if (r4 != 0) {
        u32 t7, t11, n5, n0;
        if (r5) {
            t7 = Msg_GetString(0x42a2, 0, &sp8);
        } else {
            t7 = Msg_GetString(0x42a4, 0, &sp8);
        }
        t11 = Msg_GetString((u16)(r4->f2 + 0xfa0), 0, 0);
        r5 = (Ob *)Text_GetSizeWithTerminator(t7);
        n0 = Text_GetSizeWithTerminator(t11);
        if ((u32)r5 + n0 > 0x3e) {
            UiText_SetString(r6, t7, sp8);
        } else {
            func_0204acf4((u8 *)a + 0x3a4, t7, t11);
            UiText_SetString(r6, (u8 *)a + 0x3a4, sp8);
        }
        r7 = 1;
    }
    if (a->f6) {
        r7 = 0;
    }
    r6->b22 = r7;
    sp0 = UiElement_FindById(b, 0x19);
    r7 = r4 ? 1 : 0;
    if (a->f6) {
        r7 = 0;
    }
    UiElement_SetVisibleWithChildren(sp0, r7);
    if (r4 != 0) {
        i = 0;
        goto cond;
    body:
        r5 = UiElement_FindById(b, data_ov007_021426ca[i]);
        r7 = 0;
        if (i < r4->f3) {
            UiImage_SetTextureRectIndex(r5, i < r4->f4 ? 0x44 : 0x45);
            r7 = 1;
        }
        if (a->f6) {
            r7 = 0;
        }
        r5->b22 = r7;
        i++;
    cond:
        if (i < 6) goto body;
    }
    r7 = 0;
    sp0 = UiElement_FindById(b, 0xa);
    if (a->f84 == 1) {
        V *w = *(V **)((u8 *)a + 0x3f0);
        s32 v;
        if (w == 0) {
            v = 0;
        } else {
            v = w->f9e * (w->fa6 + w->fa4) + (w->fa8 + w->fa2);
        }
        if (d == v) {
            r7 = 1;
        }
        if (a->f2) {
            r7 = 0;
        }
    }
    if (a->f6) {
        r7 = 0;
    }
    UiElement_SetVisibleWithChildren(sp0, r7);
    return 1;
}
