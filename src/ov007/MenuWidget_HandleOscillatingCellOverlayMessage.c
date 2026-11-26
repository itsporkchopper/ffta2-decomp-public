#include "types.h"

typedef struct MenuWidgetCellOverlayFlagAccess { s32 f0 : 1; s32 f1 : 1; s32 f2 : 1; s32 f3 : 1; s32 f4 : 1; } MenuWidgetCellOverlayFlagAccess;
typedef struct MenuWidgetLayoutRectAccess { u8 pad[4]; s16 x; s16 y; u16 width; u16 height; } MenuWidgetLayoutRectAccess;

extern MenuWidgetLayoutRectAccess *UiElements_BuildFromLayout(u8 *p, u32 a, u32 b, u8 *c);
extern u8 *UiElement_FindById(u8 *p, u32 n);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void UiObj_SetRect(u8 *p, s32 a, s32 b, u32 c, u32 d);
extern void UiObj_ShowTree(u8 *p);
extern void UiObj_SetDrawPriority(u8 *p, u32 v);
extern void UiObj_Destroy(u8 *p);
extern void UiObj_HideTree(u8 *p);
extern s32 Stub_ReturnZero(u8 *p, u32 v);
extern void MenuWidget_UpdateCellOverlayOscillation(u8 *p);
extern void MenuWidget_StepOscillatingCellOverlayPosition(u8 *p);

s32 MenuWidget_HandleOscillatingCellOverlayMessage(u8 *window, u32 *message)
{
    MenuWidgetCellOverlayFlagAccess *lifecycleFlags = (MenuWidgetCellOverlayFlagAccess *)(window + 0x80);
    switch (message[0]) {
    case 1: {
        u32 *initArgs = (u32 *)message[1];
        u32 layoutResource;
        MenuWidgetLayoutRectAccess *layoutRect;
        u8 *oscillatingElement;
        window[0x7c] = 0xf;
        layoutResource = *initArgs;
        if (window == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(window + 0x24, layoutResource, 8, window);
        }
        MI_CpuFill8(window + 0xb8, 0, 6);
        oscillatingElement = UiElement_FindById(window + 0x24, 0);
        *(s16 *)(window + 0xb8) = *(s16 *)(oscillatingElement + 0xc);
        *(s16 *)(window + 0xba) = *(s16 *)(oscillatingElement + 0xe);
        *(u32 *)(window + 0x80) = 0;
        UiObj_SetRect(window, layoutRect->x, layoutRect->y, layoutRect->width, layoutRect->height);
        UiObj_ShowTree(window);
        UiObj_SetDrawPriority(window, 0x63);
        if (window != 0) {
            *(u32 *)(window + 0x70) = 0x4e20;
        }
        break;
    }
    case 5:
        lifecycleFlags->f0 = 1;
        break;
    case 8:
        MenuWidget_UpdateCellOverlayOscillation(window);
        MenuWidget_StepOscillatingCellOverlayPosition(window);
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
