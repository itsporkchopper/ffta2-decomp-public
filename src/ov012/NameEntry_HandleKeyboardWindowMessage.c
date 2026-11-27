#include "types.h"
#pragma opt_propagation off

typedef struct NameEntryKeyboardListView {
    u8 pad0[0x1c];
    s16 x;
    s16 y;
    u16 width;
    u16 height;
    u8 pad1[0x7c - 0x24];
    u8 *p7c;
    u8 pad2[0xa0 - 0x80];
    s16 ha0;
    u8 pad3[0xc4 - 0xa2];
    u32 c4;
} NameEntryKeyboardListView;

typedef struct NameEntryKeyboardWindowView {
    u8 pad0[0x1c];
    s16 x;
    s16 y;
    u8 pad1[0x24 - 0x20];
    u8 sub[0x80 - 0x24];
    s32 f0 : 1;
    s32 f1 : 1;
    s32 f2 : 1;
    s32 f3 : 1;
    s32 f4 : 1;
    s32 fpad : 27;
    u8 b84;
    u8 b85;
    u8 b86;
    u8 visibleRowCount;
    u8 visibleColumnCount;
    u8 pad2;
    s16 h8a;
    s32 w8c;
    s32 w90;
    u8 pad3[4];
    s32 g0 : 1;
    s32 g1 : 1;
    s32 g2 : 1;
    s32 gpad : 29;
    NameEntryKeyboardListView *child;
    u32 messageRecipient;
    s32 listOriginX;
    s32 listOriginY;
    s32 listEndX;
    s32 listEndY;
} NameEntryKeyboardWindowView;

typedef struct NameEntryKeyboardInitArgs {
    u8 b0;
    u8 gridLayout;
    u8 gridVariant;
    u8 pad;
    s32 focusRow;
    s32 focusColumn;
    u32 layoutResourceId;
    u32 messageRecipient;
} NameEntryKeyboardInitArgs;

typedef struct NameEntryKeyboardMessageView {
    s32 messageId;
    NameEntryKeyboardInitArgs *arg;
    s32 cellIndex;
} NameEntryKeyboardMessageView;

typedef struct NameEntryLayoutRectView {
    u8 pad[4];
    s16 x;
    s16 y;
    u16 width;
    u16 height;
} NameEntryLayoutRectView;

typedef struct NameEntryTransitionStorage {
    u16 descriptorStorage[8];
} NameEntryTransitionStorage;

extern NameEntryTransitionStorage gNameEntryKeyboardTransitions;

extern void UiElements_SetTextBufferSlotBlockCount(void *, u32);
extern NameEntryLayoutRectView *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void UiObj_SetRect(NameEntryKeyboardWindowView *, s32, s32, u32, u32);
extern u8 *UiElement_FindById(void *, u32);
extern void UiList_SetItemDrawCallback(NameEntryKeyboardListView *, void *);
extern void UiList_SetScrollAndSelection(NameEntryKeyboardListView *, u32, u32, u32);
extern u8 UiList_GetVisibleRowCount(NameEntryKeyboardListView *);
extern u8 UiList_GetVisibleColumnCount(NameEntryKeyboardListView *);
extern void NameEntry_SetKeyboardGridLayout(NameEntryKeyboardWindowView *, u32);
extern void NameEntry_SetKeyboardGridVariant(NameEntryKeyboardWindowView *, u32);
extern void NameEntry_SetKeyboardFocus(NameEntryKeyboardWindowView *, s32, s32);
extern void UiObj_ConfigureTransitions(NameEntryKeyboardWindowView *, NameEntryTransitionStorage *);
extern void UiObj_ShowTree(NameEntryKeyboardWindowView *);
extern void UiObj_HideTree(NameEntryKeyboardWindowView *);
extern void UiObj_Destroy(NameEntryKeyboardWindowView *);
extern void Sound_PlayMenuEffect(u32);
extern void UiObj_CallHandler(u32, s32 *);
extern s32 Stub_ReturnZero(NameEntryKeyboardWindowView *, u32);
extern void NameEntry_PrepareKeyboardCell(void);

static inline NameEntryLayoutRectView *func_sel(NameEntryKeyboardWindowView *window, u32 layoutResourceId) {
    if (window == 0) return 0;
    return UiElements_BuildFromLayout(window->sub, layoutResourceId, 0xb, window);
}

s32 NameEntry_HandleKeyboardWindowMessage(NameEntryKeyboardWindowView *window, NameEntryKeyboardMessageView *message)
{
    NameEntryKeyboardInitArgs *initArgs;
    NameEntryLayoutRectView *layoutRect;
    NameEntryTransitionStorage transitions;
    s32 outgoingMessage[3];
    s32 focusRow, focusColumn;
    u32 d;

    switch (message->messageId) {
    case 1:
        initArgs = message->arg;
        *(u32 *)((u8 *)window + 0x98) = 0;
        window->b84 = initArgs->b0;
        window->b85 = 4;
        window->b86 = 0;
        window->w8c = -1;
        window->w90 = -1;
        window->messageRecipient = initArgs->messageRecipient;
        if (window != 0) UiElements_SetTextBufferSlotBlockCount(window->sub, 2);
        layoutRect = func_sel(window, initArgs->layoutResourceId);
        UiObj_SetRect(window, layoutRect->x, layoutRect->y, layoutRect->width, layoutRect->height);
        window->child = (NameEntryKeyboardListView *)((u32 *)UiElement_FindById(window->sub, 0))[5];
        UiList_SetItemDrawCallback(window->child, NameEntry_PrepareKeyboardCell);
        UiList_SetScrollAndSelection(window->child, 0, 0, 0);
        if (window->child != 0) window->child->c4 |= 0x40;
        window->listOriginX = window->x + window->child->x;
        window->listOriginY = window->y + window->child->y;
        window->listEndX = window->listOriginX + window->child->width;
        window->listEndY = window->listOriginY + window->child->height;
        window->visibleRowCount = UiList_GetVisibleRowCount(window->child);
        window->visibleColumnCount = UiList_GetVisibleColumnCount(window->child);
        window->h8a = window->child ? window->child->ha0 : 0;
        NameEntry_SetKeyboardGridLayout(window, initArgs->gridLayout);
        NameEntry_SetKeyboardGridVariant(window, initArgs->gridVariant);
        NameEntry_SetKeyboardFocus(window, initArgs->focusRow, initArgs->focusColumn);
        if (window != 0) window->g0 = 1;
        transitions = gNameEntryKeyboardTransitions;
        UiObj_ConfigureTransitions(window, &transitions);
        UiObj_ShowTree(window);
        if (window->child->p7c != 0) *(u32 *)(window->child->p7c + 0x70) = 0x4a38;
        break;
    case 5:
        window->f0 = 1;
        break;
    case 8:
        if (window->f1) {
            UiObj_HideTree(window);
            window->f1 = 0;
        }
        break;
    case 13:
        switch ((s32)message->arg) {
        case 0x8000: {
            s32 columnCount = window->visibleColumnCount;
            s32 cellIndex = message->cellIndex;
            focusRow = cellIndex / columnCount;
            focusColumn = cellIndex % columnCount;
            NameEntry_SetKeyboardFocus(window, focusRow, focusColumn);
            if (!window->g2) Sound_PlayMenuEffect(8);
            window->g2 = 0;
            outgoingMessage[0] = 0x13;
            outgoingMessage[1] = 0;
            outgoingMessage[2] = focusRow | (focusColumn << 16);
            UiObj_CallHandler(window->messageRecipient, outgoingMessage);
            break;
        }
        case 0x8001: {
            s32 columnCount = window->visibleColumnCount;
            s32 cellIndex = message->cellIndex;
            focusRow = cellIndex / columnCount;
            focusColumn = cellIndex % columnCount;
            outgoingMessage[0] = 0x12;
            outgoingMessage[1] = focusRow | (focusColumn << 16);
            UiObj_CallHandler(window->messageRecipient, outgoingMessage);
            break;
        }
        }
        break;
    case 6:
        window->f3 = 1;
        if (window->f4) UiObj_Destroy(window);
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
