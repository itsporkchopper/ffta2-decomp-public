#pragma opt_lifetimes off
#include "types.h"

extern u8 *UiElements_BuildFromLayout(u8 *, u32, u32, u8 *);
extern u8 *UiElement_FindById(u8 *, u32);
extern void UiElement_SetVisibleWithChildren(u8 *, u8);
extern void UiElement_SetOpacityWeightWithChildren(u8 *, u8);
extern void UiElement_UpdateImagePolygonIds(u8 *);
extern void UiElement_ClearImagePolygonIds(u8 *);
extern void UiObj_SetRect(u8 *, s32, s32, s32, s32);
extern s32 Stub_ReturnZero(u8 *, s32);

s32 CharaMake_HandleChoiceStepWindowMessage(u8 *self, u32 *msg) {
    u8 *x;
    switch (msg[0]) {
    case 1: {
        u32 *windowConfig = (u32 *)msg[2];
        u32 id = msg[1];
        u32 layoutSelector;
        *(u32 *)(self + 0x7c) = windowConfig[5];
        layoutSelector = windowConfig[0];
        x = self ? UiElements_BuildFromLayout(self + 0x24, id, layoutSelector, self) : 0;
        UiElement_SetVisibleWithChildren(UiElement_FindById(self + 0x24, 0), 0);
        UiElement_SetVisibleWithChildren(UiElement_FindById(self + 0x24, 2), 0);
        UiElement_SetVisibleWithChildren(UiElement_FindById(self + 0x24, 4), 0);
        UiObj_SetRect(self, *(s16 *)(x + 4), *(s16 *)(x + 6), *(u16 *)(x + 8), *(u16 *)(x + 0xa));
        break;
    }
    case 8:
        x = UiElement_FindById(self + 0x24, 0);
        UiElement_SetVisibleWithChildren(x, (*(u8 **)(self + 0x7c))[0x26] == 2);
        if ((*(u8 **)(self + 0x7c))[0x26] == 2) {
            UiElement_SetOpacityWeightWithChildren(x, (*(u8 **)(self + 0x7c))[0x28]);
            UiElement_UpdateImagePolygonIds(x);
        } else {
            UiElement_ClearImagePolygonIds(x);
        }
        x = UiElement_FindById(self + 0x24, 2);
        UiElement_SetVisibleWithChildren(x, (*(u8 **)(self + 0x7c))[0x26] == 1);
        if ((*(u8 **)(self + 0x7c))[0x26] == 1) {
            UiElement_SetOpacityWeightWithChildren(x, (*(u8 **)(self + 0x7c))[0x28]);
            UiElement_UpdateImagePolygonIds(x);
        } else {
            UiElement_ClearImagePolygonIds(x);
        }
        x = UiElement_FindById(self + 0x24, 4);
        UiElement_SetVisibleWithChildren(x, (*(u8 **)(self + 0x7c))[0x26] == 0);
        if ((*(u8 **)(self + 0x7c))[0x26] == 0) {
            UiElement_SetOpacityWeightWithChildren(x, (*(u8 **)(self + 0x7c))[0x28]);
            UiElement_UpdateImagePolygonIds(x);
        } else {
            UiElement_ClearImagePolygonIds(x);
        }
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
