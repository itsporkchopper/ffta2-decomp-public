#include "types.h"

typedef struct {
    u8 pad0[0x7c];
    u8 f7c;
    u8 pad1[3];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 b5 : 1;
    u32 pad80b : 26;
    u8 f84;
    u8 pad2[0x94 - 0x85];
    u8 f94[0x1d8 - 0x94];
    u8 *listState;
} MenuWidgetListWindowView;

typedef struct { u16 a, b; } MenuWidgetTransitionChunk;
typedef struct { u8 pad[4]; s16 x; s16 y; u16 width; u16 height; } MenuWidgetLayoutRectView;
typedef struct { u8 pad[0x14]; u8 *listState; } MenuWidgetListElementView;
typedef struct { u8 pad[0xbf]; u8 fbf; } MenuWidgetListByteView;

extern void UiElements_SetTextBufferSlotBlockCount(void *p, u32 i);
extern MenuWidgetLayoutRectView *UiElements_BuildFromLayout(void *p, void *a, u32 b, void *c);
extern MenuWidgetListElementView *UiElement_FindById(void *p, u32 i);
extern void UiList_SetItemDrawCallback(void *p, void *f);
extern void MenuWidget_ApplyListRecord(MenuWidgetListWindowView *o, void *a, u32 b);
extern void UiObj_SetRect(MenuWidgetListWindowView *o, s32 a, s32 b, u32 c, u32 d);
extern void MenuWidget_AdjustListViewport(MenuWidgetListWindowView *o);
extern void UiList_InitHitRects(void *a, void *b, u32 c, u32 d);
extern void UiObj_ConfigureTransitions(MenuWidgetListWindowView *o, void *p);
extern void UiObj_ShowTree(MenuWidgetListWindowView *o);
extern void HitRects_Register(void *p);
extern void UiObj_HideTree(MenuWidgetListWindowView *o);
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 Pad_GetHeld(void);
extern u32 Touch_GetFlags(void);
extern void UiList_HandleInput(void *a, u32 b, u32 c, u32 d, u32 e);
extern u32 UiObj_CallHandler(void *p);
extern void HitRects_Unregister(void *p);
extern void UiObj_Destroy(MenuWidgetListWindowView *o);
extern u32 Stub_ReturnZero(MenuWidgetListWindowView *o, u32 a);
extern void *MenuWidget_GetTimedEntryFlowLayoutResource(void);
extern void *MenuWidget_GetGridContentFlowLayoutResource(void);
extern void *ClanPub_GetResource(void);
extern u8 gMenuWidgetResourceSource[];
extern MenuWidgetTransitionChunk gMenuWidgetListTransitionPrefixStorage[];
extern void MenuWidget_DrawListRow(void);

u32 MenuWidget_HandleListMessage(MenuWidgetListWindowView *window, u32 *message)
{
    switch (message[0]) {
    case 1: {
        u8 *initArgs = (u8 *)message[1];
        void *layoutResource;
        MenuWidgetLayoutRectView *layoutRect;
        MenuWidgetTransitionChunk transitions[4];
        MenuWidgetListElementView *listElement;
        window->f7c = 2;
        window->f84 = initArgs[0];
        if (window) {
            UiElements_SetTextBufferSlotBlockCount(window->f94 - 0x70, 0x3e);
        }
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
        if (window) {
            layoutRect = UiElements_BuildFromLayout((u8 *)window + 0x24, layoutResource, 0, window);
        } else {
            layoutRect = 0;
        }
        listElement = UiElement_FindById((u8 *)window + 0x24, 0xf);
        window->listState = listElement->listState;
        {
            u8 v1 = initArgs[1];
            if (window->listState) {
                ((MenuWidgetListByteView *)window->listState)->fbf = v1;
            }
        }
        UiList_SetItemDrawCallback(window->listState, MenuWidget_DrawListRow);
        MenuWidget_ApplyListRecord(window, *(void **)(initArgs + 4), 1);
        *(u32 *)((u8 *)window + 0x80) = 0;
        UiObj_SetRect(window, layoutRect->x, layoutRect->y, layoutRect->width, layoutRect->height);
        MenuWidget_AdjustListViewport(window);
        UiList_InitHitRects(window->listState, window->f94, 0xffff, 0);
        {
            u32 i;
            MenuWidgetTransitionChunk *transitionDestination = transitions;
            MenuWidgetTransitionChunk *transitionSource = gMenuWidgetListTransitionPrefixStorage;
            for (i = 4; i != 0; i--) {
                *transitionDestination = *transitionSource;
                transitionSource++;
                transitionDestination++;
            }
        }
        UiObj_ConfigureTransitions(window, transitions);
        UiObj_ShowTree(window);
        break;
    }
    case 5:
        HitRects_Register(window->f94);
        window->b0 = 1;
        break;
    case 8:
        if (!window->b5 && window->b1) {
            UiObj_HideTree(window);
            window->b1 = 0;
        }
        break;
    case 12:
        if (!window->b5) {
            u8 *listState = window->listState;
            u32 pressedInput = Pad_GetPressed();
            u32 repeatInput = Pad_GetRepeat();
            u32 heldInput = Pad_GetHeld();
            UiList_HandleInput(listState, pressedInput, repeatInput, heldInput, Touch_GetFlags());
        }
        break;
    case 13:
        return UiObj_CallHandler(*(void **)(gMenuWidgetResourceSource + 8));
    case 4:
        HitRects_Unregister(window->f94);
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
