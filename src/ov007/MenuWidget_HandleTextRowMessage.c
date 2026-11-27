#include "types.h"

typedef struct MenuWidgetTextElementView {
    u32 pad[2];
    u32 lo : 22;
    u32 f : 1;
    u32 hi : 9;
} MenuWidgetTextElementView;
typedef struct MenuWidgetTextRowWindowView {
    s16 pad0[14];
    s16 x;
    s16 y;
    u16 width;
    u16 height;
    u8 pad1[0x24 - 0x24];
    u8 o24[0x58];
    u8 o7c_pad[0];
    u8 f7c;
    u8 pad2[3];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 b5 : 1;
    u32 pad3 : 26;
    u8 o84[0x144];
    u8 rowIndex;
    u8 pad4;
    u16 messageId;
} MenuWidgetTextRowWindowView;
typedef struct MenuWidgetLayoutRectView {
    u8 pad[4];
    s16 x;
    s16 y;
    u16 width;
    u16 height;
} MenuWidgetLayoutRectView;
typedef struct MenuWidgetTransitionStorage {
    u16 descriptorStorage[8];
} MenuWidgetTransitionStorage;
typedef struct MenuWidgetHitRect {
    s32 x, y, right, bottom;
} MenuWidgetHitRect;

extern u32 MenuWidget_GetTimedEntryFlowLayoutResource(void);
extern u32 MenuWidget_GetGridContentFlowLayoutResource(void);
extern u32 ClanPub_GetResource(void);
extern MenuWidgetLayoutRectView *UiElements_BuildFromLayout(void *a, u32 b, u32 c, void *d);
extern MenuWidgetTextElementView *UiElement_FindById(void *a, u32 b);
extern void UiText_SetMessage(MenuWidgetTextElementView *o, u32 a, u32 b);
extern void MenuWidget_SetTextRowChildVisibility(MenuWidgetTextRowWindowView *a, u32 b);
extern void UiObj_SetRect(MenuWidgetTextRowWindowView *a, s32 b, s32 c, u32 d, u32 e);
extern void HitRects_Init(void *a);
extern void HitRects_Add(void *a, MenuWidgetHitRect *r, u32 c);
extern void UiObj_ConfigureTransitions(MenuWidgetTextRowWindowView *a, MenuWidgetTransitionStorage *b);
extern void UiObj_ShowTree(MenuWidgetTextRowWindowView *a);
extern void HitRects_Register(void *a);
extern void UiObj_HideTree(MenuWidgetTextRowWindowView *a);
extern void HitRects_Unregister(void *a);
extern void UiObj_Destroy(MenuWidgetTextRowWindowView *a);
extern u32 Stub_ReturnZero(MenuWidgetTextRowWindowView *a, u32 b);
extern u8 gMenuWidgetResourceSource[];
extern MenuWidgetTransitionStorage gMenuWidgetTextRowTransitionStorage;

u32 MenuWidget_HandleTextRowMessage(MenuWidgetTextRowWindowView *window, u32 *message)
{
    switch (message[0]) {
    case 1: {
        u8 *initArgs = (u8 *)message[1];
        MenuWidgetLayoutRectView *layoutRect;
        u32 layoutResource;
        MenuWidgetHitRect hitRect;
        MenuWidgetTransitionStorage transitions;
        window->f7c = 9;
        switch (gMenuWidgetResourceSource[0]) {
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
        if (window == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout((u8 *)window + 0x24, layoutResource, 0x12, window);
        }
        *(u32 *)((u8 *)window + 0x80) = 0;
        window->rowIndex = initArgs[0];
        window->messageId = *(u16 *)(initArgs + 2);
        UiText_SetMessage(UiElement_FindById((u8 *)window + 0x24, 0xa), window->messageId, 0);
        MenuWidget_SetTextRowChildVisibility(window, *(u32 *)(initArgs + 4));
        UiObj_SetRect(window, layoutRect->x, (s16)(layoutRect->height * window->rowIndex + layoutRect->y), layoutRect->width, layoutRect->height);
        HitRects_Init((u8 *)window + 0x84);
        hitRect.x = window->x;
        hitRect.y = window->y + 2;
        hitRect.right = hitRect.x + window->width;
        hitRect.bottom = hitRect.y + window->height - 4;
        HitRects_Add((u8 *)window + 0x84, &hitRect, 8);
        transitions = gMenuWidgetTextRowTransitionStorage;
        UiObj_ConfigureTransitions(window, &transitions);
        UiObj_ShowTree(window);
        break;
    }
    case 5:
        HitRects_Register((u8 *)window + 0x84);
        window->b0 = 1;
        break;
    case 8:
        if (window->b1) {
            UiObj_HideTree(window);
            window->b1 = 0;
        }
        break;
    case 4:
        HitRects_Unregister((u8 *)window + 0x84);
        break;
    case 6:
        window->b3 = 1;
        if (window->b4) {
            UiObj_Destroy(window);
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
