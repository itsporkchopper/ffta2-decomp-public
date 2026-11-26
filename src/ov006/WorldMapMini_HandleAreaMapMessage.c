#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off

typedef struct F {
    u8 pad0[8];
    u32 lo : 22;
    u32 b22 : 1;
} F;
typedef struct R {
    u8 pad0[4]; s16 h4, h6; u16 h8, ha;
    s16 hc, he; u16 h10, h12;
} R;
typedef struct Q {
    u8 b0;
    u8 pad1[7];
    u8 b8, b9, ba, bb, bc;
} Q;
typedef struct GP {
    u8 pad0[0x74];
    s8 tab[1];
} GP;
typedef struct Ent {
    u8 pad[0x54];
} Ent;
typedef struct G {
    u8 pad0[0x1c]; u32 f1c;
    u8 pad1[0x50 - 0x20];
    u8 b50, b51, b52, b53;
    struct { s16 h0, h2; u16 h4, h6; } w[1];
    u8 pad2[0x100 - 0x5c];
    s32 f100;
} G;
typedef struct Obj {
    u8 pad[0x24];
} Obj;

extern G *data_ov006_02136200;
extern u16 data_ov006_02136100;
extern s8 data_021318a6;
extern GP *func_020e89a0(void);
extern R *UiElements_BuildFromLayout(void *, u32, s32, Obj *);
extern void UiObj_SetRect(Obj *, s32, s32, u32, u32);
extern void UiObj_SetDrawPriority(Obj *, s32);
extern void *UiElement_FindById(void *, s32);
extern s32 func_020afe10(void *);
extern R *func_020afe8c(void *, s32);
extern void UiElement_SetVisibleWithChildren(void *, s32);
extern void UiObj_ShowTree(Obj *);
extern s32 func_020cad30(s32);
extern void func_020b0b70(void *);
extern s32 func_020e88e8(s32);
extern void func_020b0b68(void *, u32);
extern Q *func_020cb7a8(s32);
extern void WorldMapMini_UpdateAreaIndicatorVisuals(s32, Obj *);
extern void WorldMapMini_UpdateAreaElementVisuals(s32, Obj *, s32);
extern s32 Stub_ReturnZero(Obj *, s32);

s32 WorldMapMini_HandleAreaMapMessage(Obj *self, u32 *ev)
{
    GP *d;
    d = func_020e89a0();
    switch (ev[0]) {
    case 1: {
        R *r;
        void *h;
        s32 n;
        u32 t = data_ov006_02136200->f1c;
        if (self == 0) {
            r = 0;
        } else {
            r = UiElements_BuildFromLayout((u8 *)self + 0x24, t, 1, self);
        }
        UiObj_SetRect(self, r->h4, r->h6, r->h8, r->ha);
        UiObj_SetDrawPriority(self, 0x64);
        h = UiElement_FindById((u8 *)self + 0x24, 0);
        n = 0;
        goto c1;
    b1:
        r = func_020afe8c(h, n);
        n++;
        *(s16 *)((u8 *)data_ov006_02136200 + n * 8 + 0x54) = r->hc;
        *(s16 *)((u8 *)data_ov006_02136200 + n * 8 + 0x56) = r->he;
        *(u16 *)((u8 *)data_ov006_02136200 + n * 8 + 0x58) = r->h10;
        *(u16 *)((u8 *)data_ov006_02136200 + n * 8 + 0x5a) = r->h12;
    c1:
        if (n < func_020afe10(h)) goto b1;
        UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)self + 0x24, 0x14), 0);
        UiObj_ShowTree(self);
        break;
    }
    case 8: {
        s32 fl;
        s32 v;
        F *e3;
        void *h;
        s32 i;

        h = UiElement_FindById((u8 *)self + 0x24, 0);
        i = 0;
        goto c2;
    b2:
        fl = func_020cad30(i + 1) != 0 ? 1 : 0;
        {
            F *e = (F *)func_020afe8c(h, i);
            func_020b0b70(e);
            e->b22 = fl;
        }
        i++;
    c2:
        if (i < func_020afe10(h)) goto b2;
        if (data_ov006_02136100 == 2) {
            i = 0;
            goto c3;
        b3:
            {
                v = *(s8 *)((u8 *)d + data_ov006_02136200->f100 * 5 + 0x74 + i);
                if (v != 0) {
                    u32 b;
                    e3 = (F *)func_020afe8c(h, v - 1);
                    if (func_020e88e8(v) == 0x20) {
                        if (data_021318a6 == v) b = data_ov006_02136200->b53; else b = data_ov006_02136200->b52;
                    } else {
                        if (data_021318a6 == v) b = data_ov006_02136200->b51; else b = data_ov006_02136200->b50;
                    }
                    func_020b0b68(e3, b);
                }
            }
            i++;
        c3:
            if (i < 5) goto b3;
            i = 0;
            goto c4;
        b4:
            {
                Q *q = func_020cb7a8(i);
                if (q->b0 != 0) {
                    WorldMapMini_UpdateAreaIndicatorVisuals(q->b8, self);
                    WorldMapMini_UpdateAreaIndicatorVisuals(q->b9, self);
                    WorldMapMini_UpdateAreaIndicatorVisuals(q->ba, self);
                    WorldMapMini_UpdateAreaIndicatorVisuals(q->bb, self);
                    WorldMapMini_UpdateAreaIndicatorVisuals(q->bc, self);
                }
            }
            i++;
        c4:
            if (i < 8) goto b4;
        } else {
            s32 n = 0;
            i = 0;
            goto c5;
        b5:
            {
                Q *q = func_020cb7a8(i);
                if (q->b0 != 0) {
                    WorldMapMini_UpdateAreaElementVisuals(q->b8, self, n);
                    WorldMapMini_UpdateAreaElementVisuals(q->b9, self, n);
                    WorldMapMini_UpdateAreaElementVisuals(q->ba, self, n);
                    WorldMapMini_UpdateAreaElementVisuals(q->bb, self, n);
                    WorldMapMini_UpdateAreaElementVisuals(q->bc, self, n);
                    n++;
                }
            }
            i++;
        c5:
            if (i < 8) goto b5;
        }
        break;
    }
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
