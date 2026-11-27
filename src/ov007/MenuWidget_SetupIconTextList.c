#include "types.h"
#pragma opt_lifetimes off
typedef struct {
    u16 messageId;
    u8 rowKind;
    u8 displayedValue;
} MenuWidgetIconTextRow;
typedef struct {
    u16 w0;
    u8 pad2[3];
    u8 sourceRowCount;
    struct {
        u16 messageOffset;
        u8 displayedValue;
        u8 pad;
    } entries[1];
} MenuWidgetIconTextSourceView;
typedef struct {
    u8 pad[0x7c];
    u8 *childWindow;
} MenuWidgetListChildView;
typedef struct {
    u8 pad[0x14];
    MenuWidgetListChildView *listState;
} MenuWidgetListElementView;
typedef struct {
    u8 pad[0x84];
    u8 f84;
    u8 pad2[0x2ec - 0x85];
    u32 f0 : 1;
    s32 f1 : 1;
    MenuWidgetIconTextSourceView *sourceData;
    MenuWidgetIconTextRow rows[4];
    u8 pad4[0x308 - 0x304];
    u8 rowCount;
    u8 pad5[0x3ec - 0x309];
    MenuWidgetListChildView *listState;
    u8 pad6[0x3f6 - 0x3f0];
    u8 cachedVisibleRowCount;
    u8 pad7[0x400 - 0x3f7];
    u32 resourceLoadGroup;
} MenuWidgetIconTextListView;
extern u32 gTextEntryDetailSubstitutionValue;
extern MenuWidgetListElementView *UiElement_FindById(void *a, u32 b);
extern u32 UiList_GetVisibleRowCount(MenuWidgetListChildView *q);
extern void UiList_SetVisibleRowCount(MenuWidgetListChildView *q, s32 index);
extern void UiElements_SetTextBufferSlotBlockCount(void *a, u32 b);
extern void UiList_SetItemDrawCallback(MenuWidgetListChildView *q, void *cb);
extern u32 ResourceLoad_GetItemIconTexture(u32 a);
extern void UiImage_SetTexture(void *a, u32 b);
extern u32 MenuWidget_DrawIconTextListItem(void);

void MenuWidget_SetupIconTextList(MenuWidgetIconTextListView *window) {
    MenuWidgetIconTextRow *row;
    u8 *childWindow;
    s32 sourceIndex;
    MenuWidgetIconTextSourceView *s;
    window->listState = UiElement_FindById((u8 *)window + 0x24, 0x65)->listState;
    if (window->cachedVisibleRowCount == 0) {
        window->cachedVisibleRowCount = UiList_GetVisibleRowCount(window->listState);
        *(u16 *)((u8 *)window->listState + 0x98) = 0;
        UiList_SetVisibleRowCount(window->listState, 0);
    }
    childWindow = window->listState ? window->listState->childWindow : 0;
    if (childWindow != 0) {
        UiElements_SetTextBufferSlotBlockCount(childWindow + 0x24, 0x3e);
    }
    UiList_SetItemDrawCallback(window->listState, MenuWidget_DrawIconTextListItem);
    if (window->f84 != 0) {
        return;
    }
    s = (MenuWidgetIconTextSourceView *)ResourceLoad_GetItemIconTexture(window->resourceLoadGroup);
    childWindow = window->listState ? window->listState->childWindow : 0;
    UiImage_SetTexture(UiElement_FindById(childWindow + 0x24, 3), (u32)s);
    window->rowCount = 0;
    window->f0 = 0;
    if (window->sourceData->w0 != 0) {
        gTextEntryDetailSubstitutionValue = window->sourceData->w0;
        row = &window->rows[window->rowCount];
        row->messageId = 0xaffa;
        row->rowKind = 0;
        row->displayedValue = 0xff;
        window->rowCount++;
        window->f0 = 1;
    }
    sourceIndex = 0;
    goto cond;
body:
    row = &window->rows[window->rowCount];
    row->messageId = s->entries[sourceIndex].messageOffset + 0x2af8;
    row->rowKind = 1;
    row->displayedValue = window->sourceData->entries[sourceIndex].displayedValue;
    sourceIndex++;
    window->rowCount++;
cond:
    s = window->sourceData;
    if (sourceIndex < s->sourceRowCount) goto body;
}
