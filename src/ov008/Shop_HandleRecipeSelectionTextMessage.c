#include "types.h"

extern const u16 gShopRecipeSelectionTextTransitions[8];
extern void UiObj_ConfigureTransitions(u32 a, void *b);
extern void UiObj_ShowTree(u32 a);
extern void UiTextPanel_Show(u32 a, u32 b, u32 c, u32 d);
extern void Shop_UpdateRecipeSelectionTextBrightness(void);
extern void UiTextPanel_HideById(u32 a);
extern void Stub_ReturnZero(u32 a, u32 b);

typedef struct { u16 v[8]; } T16;

u32 Shop_HandleRecipeSelectionTextMessage(u32 a, u32 *b)
{
    T16 t;
    switch (*b) {
    case 1:
        t = *(const T16 *)gShopRecipeSelectionTextTransitions;
        UiObj_ConfigureTransitions(a, &t);
        UiObj_ShowTree(a);
        break;
    case 3:
        UiTextPanel_Show(1, 0x4b, 0x23c8, 0);
        Shop_UpdateRecipeSelectionTextBrightness();
        break;
    case 4:
        UiTextPanel_HideById(0x4b);
        break;
    default:
        Stub_ReturnZero(a, 0);
        return;
    }
    return 0;
}
