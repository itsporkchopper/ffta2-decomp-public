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
    s16 fa2;
    s16 fa4;
    s16 fa6;
    s16 fa8;
    s16 faa;
    u8 padac[8];
    u16 hb4;
    u16 hb6;
    u8 padb8[6];
    u8 fbe;
    u8 fbf;
    u8 padc0[4];
    s32 c0 : 2;
    s32 c2 : 2;
    s32 c4 : 3;
    s32 b7 : 1;
    u32 b8 : 1;
    s32 b9 : 1;
    s32 b10 : 1;
    s32 b11 : 1;
} UiListNavigationView;
typedef struct { u8 pad[0xc4]; s32 lo : 8; s32 b8 : 1; } OS;

extern u32 UiList_GetVisibleRowCount(UiListNavigationView *o);
extern u32 UiList_GetVisibleColumnCount(UiListNavigationView *o);
extern s32 Touch_GetPos(u8 *a, u8 *b);
extern s32 HitRects_FindAt(u8 *p, s32 x, s32 y, s32 k);
extern s32 HitRects_FindFilteredIndexAt(u8 *p, s32 x, s32 y, s32 k);
extern s32 HitRects_HasOtherHitAt(u8 *p, s32 x, s32 y);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern s32 func_020b3ce8(UiListNavigationView *o);
extern s32 func_020b3a44(UiListNavigationView *o, s32 a, s32 b);
extern s32 UiList_UpdateScrollOffset(UiListNavigationView *o, s32 a, s32 b);
extern s32 func_020b3c50(UiListNavigationView *o, s32 r);
extern s32 _s32_div_f(s32 a, s32 b);

static inline s32 posf(UiListNavigationView *list)
{
    if (list == 0) return 0;
    return list->fa8 + list->fa2 + list->columnCount * (list->fa6 + list->fa4);
}
static inline s32 limf(UiListNavigationView *list)
{
    if (list != 0) return list->itemCount;
    return 0;
}
static inline s32 posB(UiListNavigationView *list)
{
    if (list != 0) return list->fa8 + list->fa2 + list->columnCount * (list->fa6 + list->fa4);
    return 0;
}
#pragma opt_lifetimes off
#pragma opt_propagation off
s32 UiList_UpdateNavigation(UiListNavigationView *list, u16 *keyMask, u16 k8, s32 flag, u16 k5)
{
    u8 touchPosition[2];
    s32 visibleColumns;
    s32 changed;
    s32 r6;
    s32 visibleRows;
    s32 old20;
    s32 old1c;
    s32 old18;
    s32 old14;
    s32 s10;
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
    old20 = list->fa4;
    old1c = list->fa2;
    old18 = list->fa6;
    old14 = list->fa8;
    if (flag != 0) goto L41c0;
    if (list->hitRects == 0) goto L41c0;
    if (Touch_GetPos(&touchPosition[1], &touchPosition[0]) == 0) goto L41c0;
    if ((k5 & 5) == 0) goto L3f0c;
    r6 = HitRects_FindAt(list->hitRects, touchPosition[1], touchPosition[0], 1);
    s10 = HitRects_FindAt(list->hitRects, touchPosition[1], touchPosition[0], 6);
    if (r6 != -1) {
        list->b11 = 0;
    }
    if ((k5 & 4) != 0) {
        list->b8 = 0;
        list->c2 = 0;
        if (r6 != -1 || s10 != -1 || HitRects_HasOtherHitAt(list->hitRects, touchPosition[1], touchPosition[0]) != 0) {
            list->b11 = 0;
        } else {
            list->b11 = 1;
        }
    }
    if (r6 == -1) goto L3fc4;
    n = func_020b3ce8(list);
    if (n + r6 != posB(list)) {
        changed = 1;
        if (func_020b3a44(list, n, n + r6) != 0) {
            UiList_UpdateScrollOffset(list, 0, 0);
        }
    }
    if (list->fa4 == old20 && list->fa6 == old18 && list->fa2 == old1c && list->fa8 == old14) {
        changed = 0;
    }
    if (changed != 0) {
        list->b8 = 1;
        return changed;
    }
    goto L3fc4;
L3f0c:
    if ((k5 & 2) == 0) goto L3fc4;
    t = HitRects_FindAt(list->hitRects, touchPosition[1], touchPosition[0], 1);
    if (t != -1) {
        if (((OS *)list)->b8 == 0) {
            *keyMask = list->hb4;
        }
    } else {
        if (list->b11 != 0 && list->b10 != 0) {
            *keyMask = list->hb6;
        } else if (list->fbf != 0) {
            if (UiTextPanel_GetTouchStateById(list->fbf) == 3) {
                *keyMask = list->hb6;
            }
        } else if (list->fbe != 0) {
            if (UiTextPanel_GetTouchStateById(list->fbe) == 3) {
                *keyMask = list->hb4;
            }
        }
    }
    list->c2 = 0;
    list->b8 = 0;
    return 0;
L3fc4:
    if (list->b7 == 0 || list->faa == 0) goto L41c0;
    if ((k5 & 0xc) == 0) goto L41c0;
    if (Touch_GetPos(&touchPosition[1], &touchPosition[0]) == 0) goto L41c0;
    r6 = HitRects_FindFilteredIndexAt(list->hitRects, touchPosition[1], touchPosition[0], 2);
    s10 = HitRects_FindAt(list->hitRects, touchPosition[1], touchPosition[0], 2);
    if (r6 != -1) {
        list->b11 = 0;
    }
    if (list->faa != 0 && r6 == 0) {
        s32 sc;
        s32 s8;
        s32 s4;
        s32 q;
        s32 a1;
        s32 hh;
        u16 hq;
        s32 ip;
        s32 a0;
        s32 k;
        u8 *p4;
        sc = list->cellHeight * visibleRows - 0x18;
        s4 = list->rowCount;
        s8 = visibleRows * sc / s4;
        if (list == 0) {
            n = 0;
        } else {
            n = list->fa8 + list->fa2 + list->columnCount * list->fa6;
        }
        q = _s32_div_f(n, list->columnCount);
        if (q < s4 - visibleRows) {
            hq = _s32_div_f(q * sc, s4);
        } else {
            hq = sc - s8;
        }
        a1 = hq + s8 / 2;
        k = s10 * 0x14;
        p4 = list->hitRects + 4;
        ip = *(s32 *)(p4 + k);
        s = touchPosition[0] - ip;
        a0 = a1 + s8 / 2;
        if (s > a0) {
            if ((list->c2 & 2) == 0) {
                flag = 0x400;
                r6 = 2;
            }
        } else if (s < a1 - s8 / 2) {
            if ((list->c2 & 1) == 0) {
                flag = 0x400;
                r6 = 1;
            }
        }
    }
    if ((k5 & 8) != 0) {
        if (r6 == 1) {
            k8 = (u16)(k8 | 0x40);
        } else if (r6 == 2) {
            k8 = (u16)(k8 | 0x80);
        }
    }
    if ((k5 & 4) != 0) {
        if (r6 == 1) {
            *keyMask = *keyMask | 0x40;
        } else if (r6 == 2) {
            *keyMask = *keyMask | 0x80;
        }
    }
L41c0:
    if (list->itemCount <= 1) return changed;
    if (list->rowCount <= 1) goto L4520;
    if ((flag & 0x400) != 0 && list->faa != 0) {
        if ((k8 & 0x40) != 0) {
            if (list->fa6 > 0) {
                list->fa6 = list->fa6 - visibleRows;
                changed = 1;
                if (list->fa6 < 0) {
                    list->fa6 = 0;
                }
            } else if (list->fa4 > 0) {
                list->fa4 = 0;
                changed = 1;
            } else if ((*keyMask & 0x40) != 0) {
                list->fa6 = list->rowCount - visibleRows;
                list->fa4 = visibleRows - 1;
                changed = 1;
            }
            changed = func_020b3c50(list, changed);
        } else if ((k8 & 0x80) != 0) {
            t = 1;
            if (visibleColumns > 1) {
                list->fa4++;
                if (posf(list) > limf(list) - 1) {
                    t = 0;
                }
                list->fa4 = list->fa4 - 1;
            }
            if (list->rowCount > list->fa6 + visibleRows) {
                list->fa6 += visibleRows;
                changed = 1;
                if (list->fa6 + visibleRows > list->rowCount) {
                    list->fa6 = list->rowCount - visibleRows;
                }
            } else {
                if (t != 0 && visibleRows - 1 > list->fa4) {
                    list->fa4 = visibleRows - 1;
                    changed = 1;
                } else if ((*keyMask & 0x80) != 0) {
                    list->fa4 = 0;
                    list->fa6 = 0;
                    changed = 1;
                }
            }
            changed = func_020b3c50(list, changed);
        }
        if (list->fa4 == old20 && list->fa6 == old18) {
            changed = 0;
        }
        if (changed != 0) {
            list->b8 = 1;
            return changed;
        }
    } else {
        if ((k8 & 0x40) != 0) {
            if (list->fa4 > 0) {
                list->fa4 = list->fa4 - 1;
                changed = 1;
            } else if (list->fa6 > 0) {
                list->fa6 = list->fa6 - 1;
                changed = 1;
            } else if ((*keyMask & 0x40) != 0) {
                list->fa6 = list->rowCount - visibleRows;
                list->fa4 = visibleRows - 1;
                changed = 1;
            }
            changed = func_020b3c50(list, changed);
        } else if ((k8 & 0x80) != 0) {
            t = 1;
            if (visibleColumns > 1) {
                list->fa4++;
                if (posf(list) > limf(list) - 1) {
                    t = 0;
                }
                list->fa4 = list->fa4 - 1;
            }
            if (t != 0 && visibleRows - 1 > list->fa4) {
                list->fa4++;
                changed = 1;
            } else if (list->rowCount - visibleRows > list->fa6) {
                list->fa6++;
                changed = 1;
            } else if ((*keyMask & 0x80) != 0) {
                list->fa4 = 0;
                list->fa6 = 0;
                changed = 1;
            }
            changed = func_020b3c50(list, changed);
        }
    }
    if (list->fa4 == old20 && list->fa6 == old18) {
        changed = 0;
    }
L4520:
    if (changed != 0) {
        list->b8 = 1;
        return changed;
    }
L4540:
    s = list->columnCount;
    if (s <= 1) goto L4710;
    if ((k8 & 0x20) != 0) {
        if (list->fa2 > 0) {
            list->fa2 = list->fa2 - 1;
            changed = 1;
        } else if (list->fa8 > 0) {
            list->fa8 = list->fa8 - 1;
            changed = 1;
        } else if ((*keyMask & 0x20) != 0) {
            list->fa8 = s - visibleColumns;
            list->fa2 = visibleColumns - 1;
            changed = 1;
        }
        goto lcond;
lbody:
        if (list->fa2 > 0) {
            list->fa2 = list->fa2 - 1;
            changed = 1;
        } else if (list->fa8 > 0) {
            list->fa8 = list->fa8 - 1;
            changed = 1;
        } else {
            goto L46f4;
        }
lcond:
        if (posf(list) <= limf(list) - 1) goto L46f4;
        goto lbody;
    } else if ((k8 & 0x10) != 0) {
        if (visibleColumns - 1 > list->fa2) {
            list->fa2++;
            changed = 1;
        } else if (s - visibleColumns > list->fa8) {
            list->fa8++;
            changed = 1;
        } else if ((*keyMask & 0x10) != 0) {
            list->fa2 = 0;
            list->fa8 = 0;
            changed = 1;
        }
        if (posf(list) > limf(list) - 1) {
            list->fa8 = 0;
            list->fa2 = 0;
            changed = 1;
        }
    }
L46f4:
    if (list->fa2 == old1c && list->fa8 == old14) {
        changed = 0;
    }
L4710:
    if (changed != 0) {
        list->b8 = 1;
    }
    return changed;
}
