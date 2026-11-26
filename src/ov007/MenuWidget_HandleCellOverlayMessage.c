#include "types.h"

typedef struct MenuWidgetCellOverlayFlagAccess { s32 f0 : 1; s32 f1 : 1; s32 f2 : 1; s32 f3 : 1; s32 f4 : 1; } MenuWidgetCellOverlayFlagAccess;
typedef struct MenuWidgetLayoutRectAccess { u8 pad[4]; s16 x; s16 y; u16 width; u16 height; } MenuWidgetLayoutRectAccess;

extern MenuWidgetLayoutRectAccess *UiElements_BuildFromLayout(u8 *p, u32 a, u32 b, u8 *c);
extern void UiObj_SetRect(u8 *p, s32 a, s32 b, u32 c, u32 d);
extern void UiObj_ShowTree(u8 *p);
extern void UiObj_Destroy(u8 *p);
extern void UiObj_HideTree(u8 *p);
extern s32 Stub_ReturnZero(u8 *p, u32 v);
extern void MenuWidget_StepCellOverlayPosition(u8 *p);

s32 MenuWidget_HandleCellOverlayMessage(u8 *window, u32 *message)
{
    MenuWidgetCellOverlayFlagAccess *lifecycleFlags = (MenuWidgetCellOverlayFlagAccess *)(window + 0x80);
    switch (message[0]) {
    case 1: {
        u32 *initArgs = (u32 *)message[1];
        u32 layoutResource;
        MenuWidgetLayoutRectAccess *layoutRect;
        window[0x7c] = 0x10;
        layoutResource = *initArgs;
        if (window == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(window + 0x24, layoutResource, 9, window);
        }
        *(u32 *)(window + 0x80) = 0;
        UiObj_SetRect(window, layoutRect->x, layoutRect->y, layoutRect->width, layoutRect->height);
        UiObj_ShowTree(window);
        if (window != 0) {
            *(u32 *)(window + 0x70) = 0xa7f8;
        }
        break;
    }
    case 5:
        lifecycleFlags->f0 = 1;
        break;
    case 8:
        MenuWidget_StepCellOverlayPosition(window);
        if (lifecycleFlags->f1) {
            UiObj_HideTree(window);
            lifecycleFlags->f1 = 0;
        }
        break;
    case 6:
        lifecycleFlags->f3 = 1;
        if (lifecycleFlags->f4) {
            UiObj_Destroy(window);
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
