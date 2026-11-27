#include "types.h"

extern u8 *UiElements_BuildFromLayout(u8 *, u32, u32, u8 *);
extern u8 *UiElement_FindById(u8 *, u32);
extern void UiElement_SetVisibleWithChildren(u8 *, u8);
extern void UiElement_SetOpacityWeightWithChildren(u8 *, u8);
extern void UiElement_UpdateImagePolygonIds(u8 *);
extern void UiElement_ClearImagePolygonIds(u8 *);
extern void UiObj_SetRect(u8 *, s32, s32, s32, s32);
extern s32 Stub_ReturnZero(u8 *, s32);

s32 CharaMake_HandleSharedImageWindowMessage(u8 *self, u32 *msg) {
    u8 *layoutHeader;
    u8 *imageElement;
    switch (msg[0]) {
    case 1: {
        u32 *windowConfig = (u32 *)msg[2];
        u32 id = msg[1];
        u32 layoutSelector;
        *(u32 *)(self + 0x7c) = windowConfig[5];
        *(u32 *)(self + 0x80) = windowConfig[1];
        *(u32 *)(self + 0x84) = windowConfig[2];
        layoutSelector = windowConfig[0];
        layoutHeader = self ? UiElements_BuildFromLayout(self + 0x24, id, layoutSelector, self) : 0;
        imageElement = UiElement_FindById(self + 0x24, *(u32 *)(self + 0x80));
        UiElement_SetVisibleWithChildren(imageElement, 0);
        UiObj_SetRect(self, *(s16 *)(layoutHeader + 4), *(s16 *)(layoutHeader + 6), *(u16 *)(layoutHeader + 8), *(u16 *)(layoutHeader + 0xa));
        break;
    }
    case 8:
        imageElement = UiElement_FindById(self + 0x24, *(u32 *)(self + 0x80));
        UiElement_SetVisibleWithChildren(imageElement, *(s8 *)(*(u8 **)(self + 0x7c) + 0x2c) > 0);
        if (*(s8 *)(*(u8 **)(self + 0x7c) + 0x2c) > 0) {
            UiElement_SetOpacityWeightWithChildren(imageElement, *(s8 *)(*(u8 **)(self + 0x7c) + 0x2c));
            UiElement_UpdateImagePolygonIds(imageElement);
        } else {
            UiElement_ClearImagePolygonIds(imageElement);
        }
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
