#include "types.h"
#pragma opt_lifetimes off
typedef struct { u32 pad : 22; u32 b22 : 1; u32 mid : 8; u32 b31 : 1; } F8;
typedef struct { u8 pad[8]; F8 f8; } B;
typedef struct { u8 pad[0x7c]; void *f7c; u8 pad80[0x44]; u32 fc4; } W0;
typedef struct { u8 pad[0x9e]; s16 f9e; s16 fa0; s16 fa2; s16 fa4; s16 fa6; s16 fa8; } WW;
typedef struct S { u8 pad[0x84]; u8 f : 1; } S;
typedef struct { u8 pad[8]; u32 f8; } Bu;
typedef struct { u8 pad[0x14]; void *f14; } E;
typedef struct { u8 pad[4]; s16 h4; s16 h6; u16 h8; u16 ha; } T;
typedef struct { u16 a, b; } Pt;
typedef struct { Pt p[4]; } P4;
typedef struct {
    u8 pad0[0x7c];
    S *f7c;
    S *f80;
    u8 b84;
    u8 pad85[3];
    void *f88;
    u8 pad8c;
    u8 b8d;
    u8 b8e;
    u8 pad8f;
    u8 f90[0x144];
    void **f1d4;
    void *f1d8;
    void *f1dc;
    void *f1e0;
    void *f1e4;
    void *f1e8;
    void *f1ec;
    B *f1f0;
    B *f1f4;
    B *f1f8;
    B *f1fc;
    B *f200;
    void *f204;
    void *f208;
    void *f20c;
} O;
typedef struct {
    u32 f0;
    u32 f4;
    u16 h8[0x500];
    u8 ba08;
    u8 ba09;
    u8 pada[2];
    u16 *fa0c;
    s32 fa10;
    u8 ba14[8];
    u8 ba1c[8];
} Q;
extern struct { u32 f0; u32 f4; Q *f8; } data_02132410;
extern const Pt data_0211b818[4];
extern u8 data_0211e1ec[];
extern T *UiElements_BuildFromLayout(void *a, u32 b, s32 c, void *d);
extern void UiObj_SetRect(void *o, s32 a, s32 b, u32 c, u32 d);
extern E *UiElement_FindById(void *a, s32 id);
extern void UiList_SetItemDrawCallback(void *w, void *fn);
extern void UiList_InitHitRects(void *w, void *a, s32 b, s32 c);
extern u32 UiList_GetVisibleRowCount(void *w);
extern void *Mem_AllocByCategory(u32 n, s32 z);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void *func_020a5278(void *a, s32 b, s32 c);
extern void func_020b0c04(void *a, void *b);
extern void UiObj_ConfigureTransitions(void *o, Pt *p);
extern void UiObj_ShowTree(void *o);
extern void Sound_PlayMenuEffect(s32 a);
extern void HitRects_Register(void *a);
extern void HitRects_Unregister(void *a);
extern s32 Pad_GetPressed(void);
extern s32 Pad_GetRepeat(void);
extern s32 Pad_GetHeld(void);
extern s32 Touch_GetFlags(void);
extern void UiList_HandleInput(void *w, s32 a, s32 b, s32 c, s32 d);
extern void ItemInfo_SetItem(u32 a);
extern void Mem_FreeAny(void *p);
extern void UiTexture_Release(void *p);
extern s32 Stub_ReturnZero(void *o, s32 a);
extern void ItemMenu_DrawItemRow(void);

s32 ItemMenu_HandleItemListEvent(O *o, s32 *m)
{
    s32 i;
    switch (m[0]) {
    case 1: {
        T *t;
        void *w;
        P4 buf;
        u32 k = data_02132410.f4;
        if (o == 0) {
            t = 0;
        } else {
            t = UiElements_BuildFromLayout((u8 *)o + 0x24, k, 3, o);
        }
        UiObj_SetRect(o, t->h4, t->h6, t->h8, t->ha);
        w = UiElement_FindById((u8 *)o + 0x24, 0x3f)->f14;
        o->f88 = w;
        if (w != 0) {
            ((W0 *)w)->fc4 |= 0x40;
        }
        UiList_SetItemDrawCallback(o->f88, ItemMenu_DrawItemRow);
        UiList_InitHitRects(o->f88, ((u8 *)o + 0x90), 0xffff, 0);
        {
            void *b = o->f88 ? ((W0 *)o->f88)->f7c : 0;
            o->f1dc = UiElement_FindById((u8 *)b + 0x24, 0);
            o->f200 = (B *)UiElement_FindById((u8 *)b + 0x24, 0x18);
            o->f1e0 = UiElement_FindById((u8 *)b + 0x24, 0x16);
            o->f1e4 = UiElement_FindById((u8 *)b + 0x24, 4);
            o->f1e8 = UiElement_FindById((u8 *)b + 0x24, 7);
            o->f1ec = UiElement_FindById((u8 *)b + 0x24, 0xa);
            o->f204 = UiElement_FindById((u8 *)b + 0x24, 0x22);
            o->f208 = UiElement_FindById((u8 *)b + 0x24, 0x25);
            o->f1f0 = (B *)UiElement_FindById((u8 *)b + 0x24, 0x13);
            o->f1f4 = (B *)UiElement_FindById((u8 *)b + 0x24, 0x12);
            o->f1f8 = (B *)UiElement_FindById((u8 *)b + 0x24, 0x11);
            o->f1fc = (B *)UiElement_FindById((u8 *)b + 0x24, 0x2d);
            o->f20c = UiElement_FindById((u8 *)b + 0x24, 0x15);
        }
        o->f1f4->f8.b22 = 0;
        o->f1f8->f8.b22 = 0;
        o->f200->f8.b31 = 1;
        o->b8d = UiList_GetVisibleRowCount(o->f88);
        o->f1d4 = Mem_AllocByCategory(o->b8d << 2, 0);
        i = 0;
        goto lc1;
        lb1:
        o->f1d4[i] = Mem_AllocByCategory(0x80, 0);
        MI_CpuFill8(o->f1d4[i], 0, 0x80);
        i++;
        lc1:
        if (i < o->b8d) goto lb1;
        o->f1d8 = func_020a5278(data_0211e1ec, o->b8d, 3);
        func_020b0c04(o->f20c, o->f1d8);
        buf = *(P4 *)data_0211b818;
        UiObj_ConfigureTransitions(o, buf.p);
        o->b84 &= ~2;
        UiObj_ShowTree(o);
        Sound_PlayMenuEffect(0xc);
        break;
    }
    case 5:
        HitRects_Register(((u8 *)o + 0x90));
        o->b84 |= 2;
        break;
    case 12: {
        void *w;
        s32 a, b, c;
        o->b8e = 0;
        w = o->f88;
        a = Pad_GetPressed();
        b = Pad_GetRepeat();
        c = Pad_GetHeld();
        UiList_HandleInput(w, a, b, c, Touch_GetFlags());
        break;
    }
    case 8: {
        WW *w;
        s32 v;
        data_02132410.f8->ba14[data_02132410.f8->fa10] = data_02132410.f8->ba09;
        w = o->f88;
        if (w == 0) {
            v = 0;
        } else {
            v = w->fa8 + w->fa2 + w->f9e * w->fa6;
        }
        data_02132410.f8->ba1c[data_02132410.f8->fa10] = v;
        break;
    }
    case 13:
        switch (m[1]) {
        case 0x8000: {
            WW *w = o->f88;
            s32 v;
            if (w == 0) {
                v = 0;
            } else {
                v = w->fa8 + w->fa2 + w->f9e * (w->fa6 + w->fa4);
            }
            data_02132410.f8->ba09 = v;
            data_02132410.f8->fa0c = &data_02132410.f8->h8[data_02132410.f8->ba09];
            if (data_02132410.f8->f4 != 2) {
                ItemInfo_SetItem(*data_02132410.f8->fa0c);
            }
            Sound_PlayMenuEffect(8);
            ((S *)o)->f = 1;
            o->f7c->f = 1;
            o->f80->f = 1;
            break;
        }
        case 0x8001:
            o->b8e = 1;
            break;
        case 0x8002:
            break;
        }
        break;
    case 4:
        HitRects_Unregister(((u8 *)o + 0x90));
        o->b84 &= ~2;
        o->b84 &= ~4;
        break;
    case 2: {
        i = 0;
        goto lc2;
        lb2:
        Mem_FreeAny(o->f1d4[i]);
        i++;
        lc2:
        if (i < o->b8d) goto lb2;
        Mem_FreeAny(o->f1d4);
        o->f1d4 = 0;
        UiTexture_Release(o->f1d8);
        break;
    }
    case 6:
        o->b84 |= 4;
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
