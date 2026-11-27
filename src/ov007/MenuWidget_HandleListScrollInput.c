#pragma opt_propagation off
#include "types.h"
typedef struct {
    u8 pad[0x96];
    s16 cellHeight;
    u8 pad2[0x9c - 0x98];
    s16 rowCount;
    s16 columnCount;
    u8 pad3[2];
    s16 cursorColumn;
    s16 fa4;
    s16 scrollRow;
    s16 scrollColumn;
} MenuWidgetScrollListStateView;
typedef struct {
    u8 pad[0x87];
    u8 viewIndex;
    u8 pad88[0x90 - 0x88];
    u32 firstHitRectTop;
    u8 pad2[0x1d6 - 0x94];
    u8 stringItemCount;
    u8 pad3[0x3e4 - 0x1d7];
    MenuWidgetScrollListStateView *stringListState;
} MenuWidgetStringListScrollWindowView;
typedef struct { s32 v; u8 pad[0x10]; } E14;
#define WW ((MenuWidgetScrollListStateView *)w8)
extern s32 UiList_GetVisibleRowCount(MenuWidgetScrollListStateView *list);
extern u16 Pad_GetHeld(void);
extern u16 Pad_GetRepeat(void);
extern u32 Touch_GetFlags(void);
extern u32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern s32 HitRects_FindFilteredIndexAt(void *hitRects, u32 x, u32 y, u32 flagMask);
extern s32 HitRects_FindAt(void *hitRects, u32 x, u32 y, u32 flagMask);
extern void UiList_SetScrollAndSelection(void *list, u32 scrollIndex, u32 selectionIndex, u32 notifySelectionChange);
extern void Sound_PlayMenuEffect(u32 effectId);

void MenuWidget_HandleListScrollInput(MenuWidgetStringListScrollWindowView *window) {
    s32 thumbCenter;
    s32 pageScrollStep;
    s32 hitRectIndex;
    s32 visibleRowCount;
    s32 scrollbarTrackHeight;
    s32 scrollbarPartIndex;
    enum { SEARCH_W40_MIN = (-2147483647 - 1), SEARCH_W40_MAX = 2147483647 } hitRectTop;
    u16 heldKeys;
    u16 repeatKeys;
    s32 thumbHeight;
    s32 s16v;
    u16 thumbOffset;
    u8 touchX, touchY;
    s32 totalRowCount;
    s32 half;
    s32 scrollAnchorIndex;
    MenuWidgetScrollListStateView *listState;
    u32 scrollChanged = 0;
    u32 touchFlags;
    if (window == 0) {
        return;
    }
    if (window->viewIndex != 0) {
        return;
    }
    listState = window->stringListState;
    if (listState == 0) {
        return;
    }
    visibleRowCount = UiList_GetVisibleRowCount(listState);
    pageScrollStep = visibleRowCount;
    if (window->stringItemCount <= visibleRowCount) {
        return;
    }
    if (listState == 0) {
        scrollAnchorIndex = 0;
    } else {
        scrollAnchorIndex = listState->columnCount * listState->scrollRow + (listState->scrollColumn + listState->cursorColumn);
    }
    heldKeys = Pad_GetHeld();
    repeatKeys = Pad_GetRepeat();
    touchFlags = Touch_GetFlags();
    if (touchFlags & 0xc) {
        if (Touch_GetPos(&touchX, &touchY) != 0) {
            scrollbarPartIndex = HitRects_FindFilteredIndexAt((u8 *)window + 0x8c, touchX, touchY, 2);
            hitRectIndex = HitRects_FindAt((u8 *)window + 0x8c, touchX, touchY, 2);
            if (scrollbarPartIndex == 0) {
                totalRowCount = listState->rowCount;
                scrollbarTrackHeight = listState->cellHeight * visibleRowCount - 0x18;
                thumbHeight = (visibleRowCount * scrollbarTrackHeight) / totalRowCount;
                if (scrollAnchorIndex >= totalRowCount - visibleRowCount) {
                    thumbOffset = scrollbarTrackHeight - thumbHeight;
                } else {
                    thumbOffset = (scrollAnchorIndex * scrollbarTrackHeight) / totalRowCount;
                }
                thumbCenter = thumbOffset + thumbHeight / 2;
                { s32 hitRectByteOffset = hitRectIndex * 0x14; u8 *firstHitRectTopAddress = (u8 *)&window->firstHitRectTop; hitRectTop = *(s32 *)(firstHitRectTopAddress + hitRectByteOffset); }
                if (touchY - hitRectTop > thumbCenter + thumbHeight / 2) {
                    heldKeys = 0x400;
                    scrollbarPartIndex = 2;
                } else if (touchY - hitRectTop < thumbCenter - thumbHeight / 2) {
                    heldKeys = 0x400;
                    scrollbarPartIndex = 1;
                }
            }
            if (touchFlags & 8) {
                if (scrollbarPartIndex == 1) {
                    repeatKeys |= 0x40;
                } else if (scrollbarPartIndex == 2) {
                    repeatKeys |= 0x80;
                }
            }
        }
    }
    if (repeatKeys & 0x40) {
        if (scrollAnchorIndex > 0) {
            if (heldKeys & 0x400) {
                scrollAnchorIndex -= visibleRowCount;
            } else {
                scrollAnchorIndex -= 1;
            }
            if (scrollAnchorIndex < 0) {
                scrollAnchorIndex = 0;
            }
            scrollChanged = 1;
        }
    } else if (repeatKeys & 0x80) {
        if (scrollAnchorIndex + visibleRowCount < window->stringItemCount) {
            if (heldKeys & 0x400) {
                scrollAnchorIndex += pageScrollStep;
            } else {
                scrollAnchorIndex += 1;
            }
            if (scrollAnchorIndex > window->stringItemCount - visibleRowCount) {
                scrollAnchorIndex = window->stringItemCount - visibleRowCount;
            }
            scrollChanged = 1;
        }
    }
    if (scrollChanged) {
        UiList_SetScrollAndSelection(window->stringListState, scrollAnchorIndex, scrollAnchorIndex, 0);
        Sound_PlayMenuEffect(8);
    }
}
