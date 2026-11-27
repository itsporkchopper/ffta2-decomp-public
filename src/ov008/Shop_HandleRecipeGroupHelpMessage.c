#include "types.h"

typedef struct {
    u8 pad[0x24];
    u8 x[0x64];
    u32 w88;
    u32 w8c;
    u32 w90;
} S;

typedef struct { u8 pad[4]; s16 h4; s16 h6; u16 h8; u16 ha; } Q;
typedef struct { u16 h[8]; } T;

extern const T gShopRecipeGroupHelpTransitions;
extern u32 ItemMenu_GetSharedLayoutResource(void);
extern Q *UiElements_BuildFromLayout(void *a, u32 b, u32 c, void *d);
extern void UiObj_SetRect(S *s, s32 a, s32 b, u32 c, u32 d);
extern void UiObj_ConfigureTransitions(S *s, T *t);
extern u32 UiElement_FindById(void *a, u32 b);
extern void UiObj_ShowTree(S *s);
extern u32 Stub_ReturnZero(S *s, u32 a);
extern void Shop_UpdateRecipeGroupHelpText(S *s);

u32 Shop_HandleRecipeGroupHelpMessage(S *s, u32 *m)
{
    Q *q;
    T t;
    u32 r;

    switch (*m) {
    case 1:
        r = ItemMenu_GetSharedLayoutResource();
        if (s == 0) {
            q = 0;
        } else {
            q = UiElements_BuildFromLayout(s->x, r, 0xb, s);
        }
        UiObj_SetRect(s, q->h4, q->h6, q->h8, q->ha);
        t = gShopRecipeGroupHelpTransitions;
        UiObj_ConfigureTransitions(s, &t);
        s->w88 = UiElement_FindById(s->x, 10);
        s->w8c = UiElement_FindById(s->x, 11);
        s->w90 = UiElement_FindById(s->x, 12);
        UiObj_ShowTree(s);
        break;
    case 0xb:
        Shop_UpdateRecipeGroupHelpText(s);
        break;
    default:
        return Stub_ReturnZero(s, 0);
    }
    return 0;
}
