#include "types.h"

typedef struct {
    u8 pad[0x7c];
    u8 *p7c;
} Y;

typedef struct {
    u8 pad[0x9e];
    s16 h9e;
    u8 pada0[2];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
    u8 padaa[0x1a];
    u32 fc4;
} X;

typedef struct {
    u8 pad[0x24];
    u8 x[0x5c];
    u32 w80;
    u32 pad84;
    X *x88;
    u32 w[0x1d];
    u8 x100[4];
} S;

typedef struct { u8 pad[4]; s16 h4; s16 h6; u16 h8; u16 ha; } Q;
typedef struct { u16 h[8]; } T;

extern u8 *gShop;
extern const T gShopRecipeGroupListTransitions;
extern void Shop_DrawRecipeGroupRow(void);

extern void func_020b18dc(void *a, u32 b);
extern u32 func_02107120(void);
extern Q *UiElements_BuildFromLayout(void *a, u32 b, u32 c, void *d);
extern void UiObj_SetRect(S *s, s32 a, s32 b, u32 c, u32 d);
extern u32 *UiElement_FindById(void *a, u32 b);
extern void UiObj_SetHitTestEnabled(X *x, u32 a);
extern void UiList_SetItemDrawCallback(X *x, void *f);
extern void UiList_InitHitRects(X *x, void *a, u32 b, u32 c);
extern void UiObj_ConfigureTransitions(S *s, T *t);
extern void UiObj_ShowTree(S *s);
extern void Sound_PlayMenuEffect(u32 a);
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 Pad_GetHeld(void);
extern u32 Touch_GetFlags(void);
extern void UiList_HandleInput(X *x, u32 a, u32 b, u32 c, u32 d);
extern void Shop_RequestRecipeGroupHelpRefresh(u32 a);
extern void Shop_SetPreviewRecipeGroup(u32 a);
extern u32 SaveData_GetFlag(u32 a);
extern void UiTextPanel_SetGroupOffset(u32 a, u32 b, u32 c);
extern void UiTextPanel_Show(u32 a, u32 b, u32 c, u32 d);
extern void UiTextPanel_SetNormalBrightnessById(u32 a, u32 b);
extern void HitRects_Register(void *a);
extern void HitRects_Unregister(void *a);
extern void UiTextPanel_HideById(u32 a);
extern u32 Stub_ReturnZero(S *s, u32 a);

#define G gShop

u32 Shop_HandleRecipeGroupListMessage(S *s, u32 *m)
{
    Q *q;
    T t;
    u32 r;
    u8 *y;
    u32 v;

    switch (m[0]) {
    case 1:
        if (s != 0) {
            func_020b18dc(s->x, 0x1e);
        }
        r = func_02107120();
        if (s == 0) {
            q = 0;
        } else {
            q = UiElements_BuildFromLayout(s->x, r, 9, s);
        }
        UiObj_SetRect(s, q->h4, q->h6, q->h8, q->ha);
        s->x88 = (X *)UiElement_FindById(s->x, 10)[5];
        if (s->x88 != 0) {
            s->x88->fc4 |= 0x40;
        }
        UiObj_SetHitTestEnabled(s->x88, 0);
        if (s->x88 != 0) {
            y = ((Y *)s->x88)->p7c;
        } else {
            y = 0;
        }
        s->w[0] = (u32)UiElement_FindById(y + 0x24, 0);
        s->w[1] = (u32)UiElement_FindById(y + 0x24, 4);
        s->w[2] = (u32)UiElement_FindById(y + 0x24, 7);
        s->w[3] = (u32)UiElement_FindById(y + 0x24, 6);
        s->w[4] = (u32)UiElement_FindById(y + 0x24, 0xb);
        s->w[5] = (u32)UiElement_FindById(y + 0x24, 0xc);
        s->w[6] = (u32)UiElement_FindById(y + 0x24, 0xd);
        s->w[7] = (u32)UiElement_FindById(y + 0x24, 0xe);
        s->w[8] = (u32)UiElement_FindById(y + 0x24, 0xf);
        s->w[9] = (u32)UiElement_FindById(y + 0x24, 0x11);
        s->w[10] = (u32)UiElement_FindById(y + 0x24, 0x12);
        s->w[11] = (u32)UiElement_FindById(y + 0x24, 0x13);
        s->w[12] = (u32)UiElement_FindById(y + 0x24, 0x14);
        s->w[13] = (u32)UiElement_FindById(y + 0x24, 0x15);
        s->w[14] = (u32)UiElement_FindById(y + 0x24, 0x17);
        s->w[15] = (u32)UiElement_FindById(y + 0x24, 0x18);
        s->w[16] = (u32)UiElement_FindById(y + 0x24, 0x19);
        s->w[17] = (u32)UiElement_FindById(y + 0x24, 0x1a);
        s->w[18] = (u32)UiElement_FindById(y + 0x24, 0x1b);
        s->w[19] = (u32)UiElement_FindById(y + 0x24, 0x1d);
        s->w[20] = (u32)UiElement_FindById(y + 0x24, 0x1e);
        s->w[21] = (u32)UiElement_FindById(y + 0x24, 0x1f);
        s->w[22] = (u32)UiElement_FindById(y + 0x24, 0x20);
        s->w[23] = (u32)UiElement_FindById(y + 0x24, 0x21);
        s->w[24] = (u32)UiElement_FindById(y + 0x24, 0x23);
        s->w[25] = (u32)UiElement_FindById(y + 0x24, 0x24);
        s->w[26] = (u32)UiElement_FindById(y + 0x24, 0x25);
        s->w[27] = (u32)UiElement_FindById(y + 0x24, 0x26);
        s->w[28] = (u32)UiElement_FindById(y + 0x24, 0x27);
        UiList_SetItemDrawCallback(s->x88, Shop_DrawRecipeGroupRow);
        UiList_InitHitRects(s->x88, s->x100, 0xffff, 0);
        if (s->x88 != 0) {
            ((u8 *)s->x88)[0xbf] = 0x4a;
        }
        t = gShopRecipeGroupListTransitions;
        UiObj_ConfigureTransitions(s, &t);
        UiObj_ShowTree(s);
        Sound_PlayMenuEffect(0xc);
        break;
    case 12:
        G[0x1717] = 0;
        {
            X *x = s->x88;
            u32 a = Pad_GetPressed();
            u32 b = Pad_GetRepeat();
            u32 c = Pad_GetHeld();
            UiList_HandleInput(x, a, b, c, Touch_GetFlags());
        }
        break;
    case 13:
        switch (m[1]) {
        case 0x8000:
            if (s->x88 == 0) {
                v = 0;
            } else {
                v = s->x88->h9e * (s->x88->ha6 + s->x88->ha4) + (s->x88->ha8 + s->x88->ha2);
            }
            G[0x1715] = v;
            if (s->x88 == 0) {
                v = 0;
            } else {
                v = s->x88->h9e * s->x88->ha6 + (s->x88->ha8 + s->x88->ha2);
            }
            G[0x1716] = v;
            *(u16 *)(G + 0x1718) = *(u16 *)(G + G[0x1715] * 0x30 + 0x334);
            Shop_RequestRecipeGroupHelpRefresh(s->w80);
            Shop_SetPreviewRecipeGroup(*(u16 *)(G + 0x1718));
            Sound_PlayMenuEffect(8);
            break;
        case 0x8001:
            if (s->x88 == 0) {
                v = 0;
            } else {
                v = s->x88->h9e * (s->x88->ha6 + s->x88->ha4) + (s->x88->ha8 + s->x88->ha2);
            }
            if (*(u16 *)(G + 0x18bc) == *(u16 *)(G + (u8)v * 0x30 + 0x334)) {
                Sound_PlayMenuEffect(0xa);
            } else {
                Sound_PlayMenuEffect(1);
                *(u32 *)G = 1;
            }
            break;
        case 0x8002:
            if (SaveData_GetFlag(0x30) != 0 || G[0x18b2] != 0) {
                G[0x1717] = 1;
                Sound_PlayMenuEffect(4);
            } else {
                Sound_PlayMenuEffect(0xa);
            }
            break;
        }
        break;
    case 3:
        UiTextPanel_SetGroupOffset(2, 0, 0xad);
        UiTextPanel_Show(0, 0x4a, 0x23de, 0);
        break;
    case 8:
        if (SaveData_GetFlag(0x30) == 0 && G[0x18b2] == 0) {
            UiTextPanel_SetNormalBrightnessById(0x4a, 0);
        } else {
            UiTextPanel_SetNormalBrightnessById(0x4a, 1);
        }
        break;
    case 5:
        HitRects_Register(s->x100);
        break;
    case 4:
        HitRects_Unregister(s->x100);
        UiTextPanel_HideById(0x4a);
        break;
    case 6:
        *(u16 *)(G + 0x18bc) = 0;
        break;
    default:
        return Stub_ReturnZero(s, 0);
    }
    return 0;
}
