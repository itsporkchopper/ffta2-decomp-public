#include "auction_sub_window_presets.h"
#include "pad.h"
#include "ui_object.h"
#include "auction_sub_state.h"
#include "ui_list.h"

typedef struct { s32 x0, y0, x1, y1; } RectBoundsView;
typedef struct {
    UiObj base; UiList *listWidget; u8 hitRectStorage[0x50]; RectBoundsView r0; u32 padx; RectBoundsView r1;
} AuctionActionChoiceWindowView;
extern AuctionSubState *gAuctionSub;

extern void UiElements_SetTextBufferSlotBlockCount(void *, u32);
extern UiLayoutHeader *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern UiElement *UiElement_FindById(void *, u32);
extern void UiList_SetItemDrawCallback(void *, void *);
extern void UiList_ConfigureGrid(void *, s32, u32, u32);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern void UiText_SetMessage(void *, u32, u32);
extern void UiList_SetScrollAndSelection(void *, u32, u32, u32);
extern void UiObj_ConfigureTransitions(void *, void *);
extern void UiList_InitHitRects(void *, void *, u32, u32);
extern void UiObj_ShowTree(void *);
extern void UiTextPanel_SetGroupOffset(u32, u32, u32);
extern void UiTextPanel_Show(u32, u32, u32, u32);
extern void HitRects_Register(void *);
extern void UiTextPanel_HideById(u32);
extern void HitRects_Unregister(void *);



extern u32 Touch_GetFlags(void);
extern void UiList_HandleInput(void *, u32, u32, u32, u32);
extern s32 Stub_ReturnZero(void *, u32);
extern s32 AuctionSub_DrawActionChoiceRow(void);

s32 AuctionSub_HandleActionChoiceListMessage(AuctionActionChoiceWindowView *object, s32 *msg)
{
    s32 rectCopy[4];
    UiTransitionPreset transitions;
    if (msg[0] <= 5) {
        if (msg[0] < 1) goto L_def;
        if (msg[0] == 1) goto L_1;
        if (msg[0] == 4) goto L_4;
        if (msg[0] != 5) goto L_def;
        goto L_5;
    } else {
        if (msg[0] > 13) goto L_def;
        if (msg[0] < 12) goto L_def;
        if (msg[0] == 12) goto L_c;
        if (msg[0] != 13) goto L_def;
        goto L_d;
    }
    {
    L_1: {
        UiLayoutHeader *layoutHeader;
        if (object != 0) {
            UiElements_SetTextBufferSlotBlockCount(&object->base.elementStorage, 0x28);
        }
        {
            u32 layoutResource = gAuctionSub->layoutResource;
            if (object != 0) {
                layoutHeader = UiElements_BuildFromLayout(&object->base.elementStorage, layoutResource, 0, object);
            } else {
                layoutHeader = 0;
            }
        }
        object->listWidget = ((UiChildListElement *)UiElement_FindById(&object->base.elementStorage, 0x18))->childList;
        UiList_SetItemDrawCallback(object->listWidget, AuctionSub_DrawActionChoiceRow);
        UiList_ConfigureGrid(object->listWidget, object->listWidget->columnCount, 6, 0);
        UiObj_SetRect(object, layoutHeader->originX, layoutHeader->originY, layoutHeader->width, layoutHeader->height);
        UiText_SetMessage(UiElement_FindById(&object->base.elementStorage, 0x19), 0x3e89, 0);
        UiList_SetScrollAndSelection(object->listWidget, 0, 4, 1);
        transitions = gAuctionSubActionChoiceTransitionStorage;
        UiObj_ConfigureTransitions(object, &transitions);
        UiList_InitHitRects(object->listWidget, object->hitRectStorage, 0xffff, 0);
        *(RectBoundsView *)rectCopy = object->r0;
        rectCopy[1] += 0x10;
        rectCopy[3] += 0x10;
        object->r0 = *(RectBoundsView *)rectCopy;
        *(RectBoundsView *)rectCopy = object->r1;
        rectCopy[1] += 0x10;
        rectCopy[3] += 0x10;
        object->r1 = *(RectBoundsView *)rectCopy;
        if (object->listWidget != 0) {
            object->listWidget->cancelTextPanelId = 1;
        }
        UiObj_ShowTree(object);
        UiTextPanel_SetGroupOffset(2, 0, 0x9d);
        UiTextPanel_Show(1, 1, 0x23de, 0);
        goto L_ret;
    }
    L_5:
        HitRects_Register(object->hitRectStorage);
        goto L_ret;
    L_4:
        UiTextPanel_HideById(1);
        HitRects_Unregister(object->hitRectStorage);
        goto L_ret;
    L_c: {
        UiList *listWidget = object->listWidget;
        u32 pressedKeys = Pad_GetPressed();
        u32 repeatKeys = Pad_GetRepeat();
        u32 heldKeys = Pad_GetHeld();
        UiList_HandleInput(listWidget, pressedKeys, repeatKeys, heldKeys, Touch_GetFlags());
        goto L_ret;
    }
    L_d:
        switch (msg[1]) {
        case 0x8000:
            break;
        case 0x8001: {
            UiList *listWidget = object->listWidget;
            s32 selectedItemIndex;
            if (listWidget == 0) {
                selectedItemIndex = 0;
            } else {
                selectedItemIndex = listWidget->columnCount * (listWidget->scrollRow + listWidget->cursorRow)
                      + (listWidget->scrollColumn + listWidget->cursorColumn);
            }
            switch (selectedItemIndex) {
            case 0: case 1: case 2: case 3:
                gAuctionSub->selectedActionChoice = selectedItemIndex;
                break;
            case 4:
                gAuctionSub->selectedActionChoice = 4;
                break;
            case 5:
                gAuctionSub->selectedActionChoice = 5;
                break;
            }
            break;
        }
        case 0x8002:
            UiList_SetScrollAndSelection(object->listWidget, 0, 4, 1);
            break;
        }
        goto L_ret;
    L_def:
        return Stub_ReturnZero(object, 0);
    }
L_ret:
    return 0;
}
