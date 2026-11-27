#include "types.h"

typedef struct MenuWidgetLayoutRectView { u8 pad[4]; s16 x; s16 y; u16 width; u16 height; } MenuWidgetLayoutRectView;
typedef struct MenuWidgetHitRegionWindowView {
    u8 pad0[0x1c];
    s16 x;
    s16 y;
    u16 width;
    u16 height;
    u8 pad24[0x7c - 0x24];
    u8 f7c;
    u8 pad7d[3];
    u32 f80_0 : 1;
    s32 f80_1 : 1;
    u32 f80_2 : 1;
    u32 f80_3 : 1;
    s32 f80_4 : 1;
} MenuWidgetHitRegionWindowView;

typedef struct MenuWidgetTransitionStorage { u16 descriptorStorage[8]; } MenuWidgetTransitionStorage;

extern u8 gMenuWidgetResourceSource;
extern MenuWidgetTransitionStorage gMenuWidgetHitRegionTransitionStorage;
extern void *MenuWidget_GetTimedEntryFlowLayoutResource(void);
extern void *MenuWidget_GetGridContentFlowLayoutResource(void);
extern void *ClanPub_GetResource(void);
extern void *UiElements_BuildFromLayout(void *a, void *b, u32 c, void *d);
extern void HitRects_Init(void *a);
extern void UiObj_SetRect(void *o, s32 a, s32 b, u32 c, u32 d);
extern void HitRects_Add(void *a, void *b, u32 c);
extern void UiObj_ConfigureTransitions(void *o, void *a);
extern void UiObj_SetDrawPriority(void *o, u32 a);
extern void UiObj_ShowTree(void *o);
extern void HitRects_SetEnabled(void *a, u32 b);
extern void HitRects_Register(void *a);
extern void HitRects_Unregister(void *a);
extern void UiObj_HideTree(void *o);
extern void UiObj_Destroy(void *o);
extern u32 Stub_ReturnZero(void *o, u32 a);

u32 MenuWidget_HandleHitRegionMessage(MenuWidgetHitRegionWindowView *window, u32 *message)
{
    switch (message[0]) {
    case 1: {
        MenuWidgetLayoutRectView *layoutRect;
        void *layoutResource;
        s32 hitRect[4];
        MenuWidgetTransitionStorage transitions;
        window->f7c = 8;
        switch (gMenuWidgetResourceSource) {
        case 0:
            layoutResource = MenuWidget_GetTimedEntryFlowLayoutResource();
            break;
        case 1:
            layoutResource = MenuWidget_GetGridContentFlowLayoutResource();
            break;
        case 2:
            layoutResource = ClanPub_GetResource();
            break;
        default:
            layoutResource = 0;
            break;
        }
        if (window == 0) layoutRect = 0;
        else layoutRect = UiElements_BuildFromLayout((u8 *)window + 0x24, layoutResource, 0xd, window);
        *(u32 *)((u8 *)window + 0x80) = 0;
        UiObj_SetRect(window, layoutRect->x, layoutRect->y, layoutRect->width, layoutRect->height);
        HitRects_Init((u8 *)window + 0x84);
        hitRect[0] = window->x;
        hitRect[1] = window->y;
        hitRect[2] = window->x + window->width;
        hitRect[3] = window->y + window->height;
        HitRects_Add((u8 *)window + 0x84, hitRect, 2);
        transitions = gMenuWidgetHitRegionTransitionStorage;
        UiObj_ConfigureTransitions(window, &transitions);
        UiObj_SetDrawPriority(window, 0x61);
        UiObj_ShowTree(window);
        break;
    }
    case 5:
        HitRects_SetEnabled((u8 *)window + 0x84, 1);
        HitRects_Register((u8 *)window + 0x84);
        window->f80_0 = 1;
        break;
    case 8:
        if (window->f80_1) {
            UiObj_HideTree(window);
            window->f80_1 = 0;
        }
        break;
    case 4:
        HitRects_SetEnabled((u8 *)window + 0x84, 0);
        HitRects_Unregister((u8 *)window + 0x84);
        break;
    case 6:
        window->f80_3 = 1;
        if (window->f80_4) {
            UiObj_Destroy(window);
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
