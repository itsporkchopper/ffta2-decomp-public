#pragma opt_propagation off
#include "menu_widget_kinds.h"
#include "pad.h"
typedef struct { s32 v; u8 pad[0x10]; } E14;
extern s32 UiList_GetVisibleRowCount(UiList *list);


extern u32 Touch_GetFlags(void);
extern u32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern s32 HitRects_FindFilteredIndexAt(void *hitRects, u32 x, u32 y, u32 flagMask);
extern s32 HitRects_FindAt(void *hitRects, u32 x, u32 y, u32 flagMask);
extern void UiList_SetScrollAndSelection(void *list, u32 scrollIndex, u32 selectionIndex, u32 notifySelectionChange);
extern void Sound_PlayMenuEffect(u32 effectId);

void MenuWidget_HandleListScrollInput(MenuWidgetContentLists *window) {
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
    UiList *listState;
    u32 scrollChanged = 0;
    u32 touchFlags;
    if (window == 0) {
        return;
    }
    if (window->viewIndex != 0) {
        return;
    }
    listState = window->stringList;
    if (listState == 0) {
        return;
    }
    visibleRowCount = UiList_GetVisibleRowCount(listState);
    pageScrollStep = visibleRowCount;
    if (window->stringSegmentCount <= visibleRowCount) {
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
            scrollbarPartIndex = HitRects_FindFilteredIndexAt(window->hitRects, touchX, touchY, 2);
            hitRectIndex = HitRects_FindAt(window->hitRects, touchX, touchY, 2);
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
                { s32 hitRectByteOffset = hitRectIndex * 0x14; u8 *firstHitRectTopAddress = &window->hitRects[4]; hitRectTop = *(s32 *)(firstHitRectTopAddress + hitRectByteOffset); }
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
        if (scrollAnchorIndex + visibleRowCount < window->stringSegmentCount) {
            if (heldKeys & 0x400) {
                scrollAnchorIndex += pageScrollStep;
            } else {
                scrollAnchorIndex += 1;
            }
            if (scrollAnchorIndex > window->stringSegmentCount - visibleRowCount) {
                scrollAnchorIndex = window->stringSegmentCount - visibleRowCount;
            }
            scrollChanged = 1;
        }
    }
    if (scrollChanged) {
        UiList_SetScrollAndSelection(window->stringList, scrollAnchorIndex, scrollAnchorIndex, 0);
        Sound_PlayMenuEffect(8);
    }
}
