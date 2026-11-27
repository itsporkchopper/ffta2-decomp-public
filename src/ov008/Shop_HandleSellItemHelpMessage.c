#include "types.h"

typedef struct { u16 h[8]; } L;
typedef struct { u8 pad[4]; s16 a; s16 b; u16 c; u16 d; } R;
typedef struct {
    u8 pad[0x24];
    u8 f24[0x64];
    u32 o88;
    u32 o8c;
    u32 o90;
} O;
extern L gShopSellItemHelpTransitions;
extern u32 ItemMenu_GetSharedLayoutResource(void);
extern R *UiElements_BuildFromLayout(void *a, u32 b, u32 c, void *d);
extern void UiObj_SetRect(O *o, s32 a, s32 b, u32 c, u32 d);
extern void UiObj_ConfigureTransitions(O *o, L *l);
extern u32 UiElement_FindById(void *a, u32 b);
extern void UiObj_ShowTree(O *o);
extern void ItemMenu_ShowHelpNumericWindow(u32 a, s32 b);
extern u32 Stub_ReturnZero(O *o, u32 a);
extern void Shop_UpdateSellItemHelpText(O *o);

static inline R *getr(O *x, u32 t)
{
    if (x == 0) {
        return 0;
    }
    return UiElements_BuildFromLayout(x->f24, t, 0x14, x);
}

u32 Shop_HandleSellItemHelpMessage(O *o, u32 *msg)
{
    switch (*msg) {
    case 1: {
        R *r;
        L l;
        u32 t = ItemMenu_GetSharedLayoutResource();
        r = getr(o, t);
        UiObj_SetRect(o, r->a, r->b, r->c, r->d);
        l = gShopSellItemHelpTransitions;
        UiObj_ConfigureTransitions(o, &l);
        o->o88 = UiElement_FindById(o->f24, 0xa);
        o->o8c = UiElement_FindById(o->f24, 0xb);
        o->o90 = UiElement_FindById(o->f24, 0xc);
        UiObj_ShowTree(o);
        break;
    }
    case 5:
        ItemMenu_ShowHelpNumericWindow(0, -0x3d);
        break;
    case 8:
        Shop_UpdateSellItemHelpText(o);
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
