#include "types.h"

typedef struct UiListNavigationView {
    u8 pad0[0x8c];
    u8 *hitRects;
    u8 pad90[6];
    s16 cellHeight;
    u8 pad98[4];
    s16 rowCount;
    s16 columnCount;
    s16 itemCount;
    s16 cursorColumn;
    s16 cursorRow;
    s16 scrollRow;
    s16 scrollColumn;
    s16 hasScrollableRows;
    u8 padac[8];
    u16 confirmKeyMask;
    u16 cancelKeyMask;
    u8 padb8[6];
    u8 confirmTextPanelId;
    u8 cancelTextPanelId;
    u8 padc0[4];
    s32 scrollbarSideMode : 2;
    s32 c2 : 2;
    s32 c4 : 3;
    s32 scrollbarEnabled : 1;
    u32 selectionChangedLatch : 1;
    s32 b9 : 1;
    s32 outsideTouchCancelEnabled : 1;
    s32 outsideTouchPending : 1;
} UiListNavigationView;
typedef struct { u8 pad[0xc4]; s32 lo : 8; s32 selectionChangedLatch : 1; } UiListSignedNavigationFlagAccess;

extern u32 UiList_GetVisibleRowCount(UiListNavigationView *listWidget);
extern u32 UiList_GetVisibleColumnCount(UiListNavigationView *listWidget);
extern s32 Touch_GetPos(u8 *xOut, u8 *yOut);
extern s32 HitRects_FindAt(u8 *hitRects, s32 touchX, s32 touchY, s32 filterMask);
extern s32 HitRects_FindFilteredIndexAt(u8 *hitRects, s32 touchX, s32 touchY, s32 filterMask);
extern s32 HitRects_HasOtherHitAt(u8 *excludedHitRects, s32 touchX, s32 touchY);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern s32 UiList_GetTopRowStartIndex(UiListNavigationView *listWidget);
extern s32 UiList_SetCursorAndScrollFromIndices(UiListNavigationView *listWidget, s32 firstVisibleIndex, s32 selectedIndex);
extern s32 UiList_UpdateScrollOffset(UiListNavigationView *listWidget, s32 a, s32 b);
extern s32 UiList_BacktrackRowsPastItemEnd(UiListNavigationView *listWidget, s32 changed);
extern s32 _s32_div_f(s32 dividend, s32 divisor);

static inline s32 posf(UiListNavigationView *list)
{
    if (list == 0) return 0;
    return list->scrollColumn + list->cursorColumn + list->columnCount * (list->scrollRow + list->cursorRow);
}
static inline s32 limf(UiListNavigationView *list)
{
    if (list != 0) return list->itemCount;
    return 0;
}
static inline s32 posB(UiListNavigationView *list)
{
    if (list != 0) return list->scrollColumn + list->cursorColumn + list->columnCount * (list->scrollRow + list->cursorRow);
    return 0;
}
#pragma opt_lifetimes off
#pragma opt_propagation off
s32 UiList_UpdateNavigation(UiListNavigationView *list, u16 *keyMask, u16 navigationKeys, s32 flag, u16 touchInputBits)
{
    u8 touchYX[2];
    s32 visibleColumns;
    s32 changed;
    s32 r6;
    s32 visibleRows;
    s32 previousCursorRow;
    s32 previousCursorColumn;
    s32 previousScrollRow;
    s32 previousScrollColumn;
    s32 hitRectIndex;
    s32 n;
    s32 lim;
    s32 t;
    s32 s;

    visibleRows = (s16)UiList_GetVisibleRowCount(list);
    visibleColumns = (s16)UiList_GetVisibleColumnCount(list);
    if (visibleRows > list->rowCount) {
        visibleRows = list->rowCount;
    }
    if (list->columnCount < visibleColumns) {
        visibleColumns = list->columnCount;
    }
    changed = 0;
    previousCursorRow = list->cursorRow;
    previousCursorColumn = list->cursorColumn;
    previousScrollRow = list->scrollRow;
    previousScrollColumn = list->scrollColumn;
    if (flag != 0) goto L41c0;
    if (list->hitRects == 0) goto L41c0;
    if (Touch_GetPos(&touchYX[1], &touchYX[0]) == 0) goto L41c0;
    if ((touchInputBits & 5) == 0) goto L3f0c;
    r6 = HitRects_FindAt(list->hitRects, touchYX[1], touchYX[0], 1);
    hitRectIndex = HitRects_FindAt(list->hitRects, touchYX[1], touchYX[0], 6);
    if (r6 != -1) {
        list->outsideTouchPending = 0;
    }
    if ((touchInputBits & 4) != 0) {
        list->selectionChangedLatch = 0;
        list->c2 = 0;
        if (r6 != -1 || hitRectIndex != -1 || HitRects_HasOtherHitAt(list->hitRects, touchYX[1], touchYX[0]) != 0) {
            list->outsideTouchPending = 0;
        } else {
            list->outsideTouchPending = 1;
        }
    }
    if (r6 == -1) goto L3fc4;
    n = UiList_GetTopRowStartIndex(list);
    if (n + r6 != posB(list)) {
        changed = 1;
        if (UiList_SetCursorAndScrollFromIndices(list, n, n + r6) != 0) {
            UiList_UpdateScrollOffset(list, 0, 0);
        }
    }
    if (list->cursorRow == previousCursorRow && list->scrollRow == previousScrollRow && list->cursorColumn == previousCursorColumn && list->scrollColumn == previousScrollColumn) {
        changed = 0;
    }
    if (changed != 0) {
        list->selectionChangedLatch = 1;
        return changed;
    }
    goto L3fc4;
L3f0c:
    if ((touchInputBits & 2) == 0) goto L3fc4;
    t = HitRects_FindAt(list->hitRects, touchYX[1], touchYX[0], 1);
    if (t != -1) {
        if (((UiListSignedNavigationFlagAccess *)list)->selectionChangedLatch == 0) {
            *keyMask = list->confirmKeyMask;
        }
    } else {
        if (list->outsideTouchPending != 0 && list->outsideTouchCancelEnabled != 0) {
            *keyMask = list->cancelKeyMask;
        } else if (list->cancelTextPanelId != 0) {
            if (UiTextPanel_GetTouchStateById(list->cancelTextPanelId) == 3) {
                *keyMask = list->cancelKeyMask;
            }
        } else if (list->confirmTextPanelId != 0) {
            if (UiTextPanel_GetTouchStateById(list->confirmTextPanelId) == 3) {
                *keyMask = list->confirmKeyMask;
            }
        }
    }
    list->c2 = 0;
    list->selectionChangedLatch = 0;
    return 0;
L3fc4:
    if (list->scrollbarEnabled == 0 || list->hasScrollableRows == 0) goto L41c0;
    if ((touchInputBits & 0xc) == 0) goto L41c0;
    if (Touch_GetPos(&touchYX[1], &touchYX[0]) == 0) goto L41c0;
    r6 = HitRects_FindFilteredIndexAt(list->hitRects, touchYX[1], touchYX[0], 2);
    hitRectIndex = HitRects_FindAt(list->hitRects, touchYX[1], touchYX[0], 2);
    if (r6 != -1) {
        list->outsideTouchPending = 0;
    }
    if (list->hasScrollableRows != 0 && r6 == 0) {
        s32 scrollbarInnerHeight;
        s32 thumbHeight;
        s32 totalRows;
        s32 scrollRowQuotient;
        s32 thumbCenterOffset;
        s32 hh;
        u16 thumbOffset;
        s32 hitRectTop;
        s32 thumbBottomOffset;
        s32 hitRectByteOffset;
        u8 *hitRectY0Base;
        scrollbarInnerHeight = list->cellHeight * visibleRows - 0x18;
        totalRows = list->rowCount;
        thumbHeight = visibleRows * scrollbarInnerHeight / totalRows;
        if (list == 0) {
            n = 0;
        } else {
            n = list->scrollColumn + list->cursorColumn + list->columnCount * list->scrollRow;
        }
        scrollRowQuotient = _s32_div_f(n, list->columnCount);
        if (scrollRowQuotient < totalRows - visibleRows) {
            thumbOffset = _s32_div_f(scrollRowQuotient * scrollbarInnerHeight, totalRows);
        } else {
            thumbOffset = scrollbarInnerHeight - thumbHeight;
        }
        thumbCenterOffset = thumbOffset + thumbHeight / 2;
        hitRectByteOffset = hitRectIndex * 0x14;
        hitRectY0Base = list->hitRects + 4;
        hitRectTop = *(s32 *)(hitRectY0Base + hitRectByteOffset);
        s = touchYX[0] - hitRectTop;
        thumbBottomOffset = thumbCenterOffset + thumbHeight / 2;
        if (s > thumbBottomOffset) {
            if ((list->c2 & 2) == 0) {
                flag = 0x400;
                r6 = 2;
            }
        } else if (s < thumbCenterOffset - thumbHeight / 2) {
            if ((list->c2 & 1) == 0) {
                flag = 0x400;
                r6 = 1;
            }
        }
    }
    if ((touchInputBits & 8) != 0) {
        if (r6 == 1) {
            navigationKeys = (u16)(navigationKeys | 0x40);
        } else if (r6 == 2) {
            navigationKeys = (u16)(navigationKeys | 0x80);
        }
    }
    if ((touchInputBits & 4) != 0) {
        if (r6 == 1) {
            *keyMask = *keyMask | 0x40;
        } else if (r6 == 2) {
            *keyMask = *keyMask | 0x80;
        }
    }
L41c0:
    if (list->itemCount <= 1) return changed;
    if (list->rowCount <= 1) goto L4520;
    if ((flag & 0x400) != 0 && list->hasScrollableRows != 0) {
        if ((navigationKeys & 0x40) != 0) {
            if (list->scrollRow > 0) {
                list->scrollRow = list->scrollRow - visibleRows;
                changed = 1;
                if (list->scrollRow < 0) {
                    list->scrollRow = 0;
                }
            } else if (list->cursorRow > 0) {
                list->cursorRow = 0;
                changed = 1;
            } else if ((*keyMask & 0x40) != 0) {
                list->scrollRow = list->rowCount - visibleRows;
                list->cursorRow = visibleRows - 1;
                changed = 1;
            }
            changed = UiList_BacktrackRowsPastItemEnd(list, changed);
        } else if ((navigationKeys & 0x80) != 0) {
            t = 1;
            if (visibleColumns > 1) {
                list->cursorRow++;
                if (posf(list) > limf(list) - 1) {
                    t = 0;
                }
                list->cursorRow = list->cursorRow - 1;
            }
            if (list->rowCount > list->scrollRow + visibleRows) {
                list->scrollRow += visibleRows;
                changed = 1;
                if (list->scrollRow + visibleRows > list->rowCount) {
                    list->scrollRow = list->rowCount - visibleRows;
                }
            } else {
                if (t != 0 && visibleRows - 1 > list->cursorRow) {
                    list->cursorRow = visibleRows - 1;
                    changed = 1;
                } else if ((*keyMask & 0x80) != 0) {
                    list->cursorRow = 0;
                    list->scrollRow = 0;
                    changed = 1;
                }
            }
            changed = UiList_BacktrackRowsPastItemEnd(list, changed);
        }
        if (list->cursorRow == previousCursorRow && list->scrollRow == previousScrollRow) {
            changed = 0;
        }
        if (changed != 0) {
            list->selectionChangedLatch = 1;
            return changed;
        }
    } else {
        if ((navigationKeys & 0x40) != 0) {
            if (list->cursorRow > 0) {
                list->cursorRow = list->cursorRow - 1;
                changed = 1;
            } else if (list->scrollRow > 0) {
                list->scrollRow = list->scrollRow - 1;
                changed = 1;
            } else if ((*keyMask & 0x40) != 0) {
                list->scrollRow = list->rowCount - visibleRows;
                list->cursorRow = visibleRows - 1;
                changed = 1;
            }
            changed = UiList_BacktrackRowsPastItemEnd(list, changed);
        } else if ((navigationKeys & 0x80) != 0) {
            t = 1;
            if (visibleColumns > 1) {
                list->cursorRow++;
                if (posf(list) > limf(list) - 1) {
                    t = 0;
                }
                list->cursorRow = list->cursorRow - 1;
            }
            if (t != 0 && visibleRows - 1 > list->cursorRow) {
                list->cursorRow++;
                changed = 1;
            } else if (list->rowCount - visibleRows > list->scrollRow) {
                list->scrollRow++;
                changed = 1;
            } else if ((*keyMask & 0x80) != 0) {
                list->cursorRow = 0;
                list->scrollRow = 0;
                changed = 1;
            }
            changed = UiList_BacktrackRowsPastItemEnd(list, changed);
        }
    }
    if (list->cursorRow == previousCursorRow && list->scrollRow == previousScrollRow) {
        changed = 0;
    }
L4520:
    if (changed != 0) {
        list->selectionChangedLatch = 1;
        return changed;
    }
L4540:
    s = list->columnCount;
    if (s <= 1) goto L4710;
    if ((navigationKeys & 0x20) != 0) {
        if (list->cursorColumn > 0) {
            list->cursorColumn = list->cursorColumn - 1;
            changed = 1;
        } else if (list->scrollColumn > 0) {
            list->scrollColumn = list->scrollColumn - 1;
            changed = 1;
        } else if ((*keyMask & 0x20) != 0) {
            list->scrollColumn = s - visibleColumns;
            list->cursorColumn = visibleColumns - 1;
            changed = 1;
        }
        goto lcond;
lbody:
        if (list->cursorColumn > 0) {
            list->cursorColumn = list->cursorColumn - 1;
            changed = 1;
        } else if (list->scrollColumn > 0) {
            list->scrollColumn = list->scrollColumn - 1;
            changed = 1;
        } else {
            goto L46f4;
        }
lcond:
        if (posf(list) <= limf(list) - 1) goto L46f4;
        goto lbody;
    } else if ((navigationKeys & 0x10) != 0) {
        if (visibleColumns - 1 > list->cursorColumn) {
            list->cursorColumn++;
            changed = 1;
        } else if (s - visibleColumns > list->scrollColumn) {
            list->scrollColumn++;
            changed = 1;
        } else if ((*keyMask & 0x10) != 0) {
            list->cursorColumn = 0;
            list->scrollColumn = 0;
            changed = 1;
        }
        if (posf(list) > limf(list) - 1) {
            list->scrollColumn = 0;
            list->cursorColumn = 0;
            changed = 1;
        }
    }
L46f4:
    if (list->cursorColumn == previousCursorColumn && list->scrollColumn == previousScrollColumn) {
        changed = 0;
    }
L4710:
    if (changed != 0) {
        list->selectionChangedLatch = 1;
    }
    return changed;
}
