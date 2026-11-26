#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#include "types.h"

#define XCAT2(a, b) a##b
#define XCAT(a, b) XCAT2(a, b)
#define WAITC(cnt, cond) \
    goto XCAT(c_, __LINE__); \
    XCAT(b_, __LINE__) : a->fc(cnt); \
    XCAT(c_, __LINE__) : if (cond) goto XCAT(b_, __LINE__);

typedef struct A { u8 pad[0xc]; void (*fc)(s32); } A;
typedef struct P {
    s32 f0;
    s32 f4;
    u16 h8[0x100];
    u8 rows[8][0x100];
    u8 fa08;
    u8 fa09;
    u8 pada[2];
    u16 *fa0c;
    s32 fa10;
    u8 fa14[8];
    u8 fa1c[8];
    u8 fa24[8];
} P;
typedef struct G {
    s32 f0;
    u32 f4;
    P *f8;
    void *fc;
    u8 b10;
    u8 b11;
    u8 b12;
    u8 pad13;
    s32 f14;
} G;
typedef struct X {
    u32 f0;
    s32 f4;
    u8 b8;
} X;
typedef struct Fl {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
} Fl;
typedef struct O {
    u8 pad0[0x7c];
    struct O *f7c;
    struct O *f80;
    Fl f84;
    u8 pad85[3];
    void *f88;
    s8 b8c;
    u8 pad8d;
    u8 b8e;
} O;
typedef struct Wd {
    u32 lo : 2;
    u32 b2 : 1;
} Wd;
typedef struct It {
    u8 pad[0x24];
    u8 lo : 5;
    u8 b5 : 1;
} It;
typedef struct Idb {
    u16 id;
    u8 a;
    u8 b;
} Idb;

extern G data_02132410;
extern X data_0211e82c;
extern char abs_0000c358[];
extern char abs_0000c35f[];
extern char abs_0000c35a[];
extern char abs_0000c359[];
extern char abs_0000c361[];

extern s32 SystemData_GetTable(s32);
extern void SystemData_LoadTable(s32, s32);
extern s32 SystemData_PollLoads(void);
extern void *UiObj_Create(void *, s32, void *, s32);
extern void ItemMenu_HandleCategoryPanelEvent();
extern void ItemMenu_HandleItemListEvent();
extern O *ItemMenu_CreateHelpPanel(void);
extern O *func_02108430(void);
extern void UiObj_ShowTree(void *);
extern s32 ItemMenu_BuildItemList(u16 *, s32);
extern void ItemMenu_SetItemCategory(void *, s32, s32);
extern void ItemInfo_SetItem(u32);
extern void MenuTransition_Start(s32, void *);
extern void func_ov008_02138d6c(void);
extern void func_ov008_02138e04(void);
extern s32 func_020e649c(void);
extern s32 func_ov008_02138e80(void);
extern u16 *Unit_GetProperty(void *, s32);
extern void *func_020a0c74(void);
extern void func_020efae0(void *, void *, s32, void *);
extern s32 Inventory_GetOwnedCount(s32);
extern s32 func_0210a3d0(u32);
extern void func_020b3be0(void *, s32, s32, s32);
extern s32 func_0210aa3c(void);
extern void func_0210a3b0(s32);
extern void UiObj_SetHitTestEnabled();
extern s32 func_0210a5f8(s32);
extern void ItemMenu_DismissPanels(s32, s32, void *, void *, void *, void *, void *);
extern void Sound_PlayMenuEffect(s32);
extern s32 func_0210a3c0(void);
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_FindAt(void *, s32, s32, s32);
extern s32 ItemMenu_GetBuyPrice(u32);
extern s32 ItemMenu_CheckPurchase(u32, s32, s32);
extern s32 MenuText_OpenMessageWindow(s32, s32, s32, s32);
extern s32 Obj_GetStateById(s32);
extern void Obj_DestroyById(s32 *);
extern s32 Inventory_GetEquippedCount(u32);
extern s32 ItemMenu_CheckSale(u32, u32, u32);
extern void *ItemData_GetRecord(u32);
extern void MenuText_ShowModalMessage(void *, void *, s32, s32, s32, s32);
extern void ItemMenu_OpenQuantitySelector(s32, s32);
extern void ItemMenu_MoveCategorySelection(s32, s32);
extern s32 func_ov008_02138f5c(void);
extern void func_ov008_02138f08(s32);
extern void ItemInfo_RequestDetailView(s32);
extern void ItemInfo_RequestItemTransition(u32, s32, void *);
extern void func_ov008_02138e8c(u32);
extern s32 ItemMenu_PollQuantitySelectorOpen(void);
extern void UiTextPanel_SetNormalBrightnessById(s32, s32);
extern s32 ItemMenu_PollQuantitySelectorClosed(void);
extern s32 ItemMenu_GetSellPrice(u32);
extern s32 ItemMenu_GetQuantityTouchRegion(void);
extern void ItemMenu_RequestQuantitySelectorClose(void);
extern void func_020f2088(u32, s32);
extern void func_020e63cc(s32);
extern s32 func_020e6448(void);
extern void Inventory_AdjustQuantity(u32, s32);
extern void func_0210a534(u32, s32);
extern s32 func_020bd270(void);
extern void ItemMenu_SetQuantity(u8);
extern void Sound_PlayMenuExtEffect(s32);
extern s32 UiObj_TestRegistryAbsence(void *);
extern s32 func_ov008_02138edc(void);
extern void func_ov008_02138db0(void);
extern void SystemData_FreeTable(s32);

void ItemMenu_RunItemList(A *a)
{
    s32 r4;
    s32 r5;
    O *r6;
    O *r7;
    O *r8;
    s32 r10;
    s32 r11;
    u16 b244[0x100];
    u16 b44[0x100];
    s32 sp40;
    Idb idb;
    s32 sp38;
    u8 sp35;
    u8 sp34;
    s32 flag;
    O *x2c;
    u16 sp28;
    s32 sp24;
    void *sp20;
    s32 sp1c;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    u32 sp0c;
    u32 inp;
    u32 lim;

    flag = 0;
    if (SystemData_GetTable(0xc) == 0) {
        flag = 1;
        SystemData_LoadTable(0xc, -1);
        r4 = 1;
        WAITC(r4, SystemData_PollLoads() == 0)
    }
    r6 = UiObj_Create(0, 0x21c, ItemMenu_HandleCategoryPanelEvent, 0);
    r7 = UiObj_Create(0, 0x210, ItemMenu_HandleItemListEvent, 0);
    r8 = ItemMenu_CreateHelpPanel();
    x2c = func_02108430();
    r6->f80 = r7;
    r7->f7c = r6;
    r7->f80 = r8;
    r8->f7c = r7;
    r8->f80 = x2c;
    x2c->f7c = r8;
    UiObj_ShowTree(r8);
    data_02132410.f8->f0 = 1;
    if (data_02132410.f8->f4 != 2) {
        r10 = 0;
        r4 = 7;
        goto c_loop1;
    b_loop1:
        if (ItemMenu_BuildItemList(b244, (u8)r4) != 0) {
            r10 = r4;
            data_02132410.f8->fa24[r4] = 0;
        } else {
            data_02132410.f8->fa24[r4] = 1;
        }
        r4 = r4 - 1;
    c_loop1:
        if (r4 >= 0) goto b_loop1;
        ItemMenu_SetItemCategory(r7, (u8)r10, 1);
        ItemInfo_SetItem(*data_02132410.f8->fa0c);
        MenuTransition_Start(5, a);
        data_02132410.f0 = 0;
        func_ov008_02138d6c();
        func_ov008_02138e04();
        r4 = 1;
        WAITC(r4, func_020e649c() != 4)
        r4 = 1;
        WAITC(r4, func_ov008_02138e80() == 0)
        goto L_929c;
    }
    sp28 = Unit_GetProperty(data_02132410.fc, 0x25)[data_02132410.b10];
    if (((Wd *)func_020a0c74())->b2 == 1) {
        r4 = 0;
        goto c_fill;
    b_fill:
        data_02132410.f8->fa24[r4] = 1;
        r4 = r4 + 1;
    c_fill:
        if (r4 < 8) goto b_fill;
    } else {
        data_02132410.f8->fa24[7] = 1;
    }
    r4 = 0;
    goto c_outer;
b_outer:
    r11 = ItemMenu_BuildItemList(b44, (u8)r4);
    r5 = 0;
    goto c_inner;
b_inner:
    idb.a = 0;
    idb.b = 1;
    idb.id = b44[r5];
    func_020efae0(data_02132410.fc, &idb, data_02132410.b10, &sp40);
    if (sp40 != 0) {
        data_02132410.f8->fa24[r4] = 0;
        if (Inventory_GetOwnedCount(b44[r5]) < 0x63) {
            data_02132410.f8->rows[r4][r5] &= ~1;
        } else {
            data_02132410.f8->rows[r4][r5] |= 1;
        }
    } else {
        data_02132410.f8->rows[r4][r5] |= 1;
    }
    r5 = r5 + 1;
c_inner:
    if (r5 < r11) goto b_inner;
    r4 = r4 + 1;
c_outer:
    if (r4 < 7) goto b_outer;
    {
        s32 idx = data_0211e82c.f4;
        if (idx == 9) {
            idx = func_0210a3d0(sp28);
            if (idx == 9 || data_02132410.f8->fa24[idx] == 1) {
                idx = 0;
                r4 = 0;
                goto c_find;
            b_find:
                if (data_02132410.f8->fa24[r4] == 0) {
                    idx = r4;
                    goto L_9200;
                }
                r4 = r4 + 1;
            c_find:
                if (r4 < 7) goto b_find;
            }
        }
    L_9200:
        ItemMenu_SetItemCategory(r7, (u8)idx, 1);
    }
    if (data_0211e82c.f4 != 9) {
        data_02132410.f8->fa09 = data_02132410.b12;
        {
            u8 c = data_02132410.b12;
            data_02132410.f8->fa0c = &data_02132410.f8->h8[c];
            data_02132410.f8->fa14[data_0211e82c.f4] = c;
        }
        data_02132410.f8->fa1c[data_0211e82c.f4] = data_02132410.b11;
        func_020b3be0(r7->f88, data_02132410.b11, data_02132410.b12, 0);
    }
    r4 = 1;
    WAITC(r4, func_0210aa3c() == 0)
L_929c:
    if (data_02132410.f8->f4 == 2) func_0210a3b0(2);
L_92b8:
    if (data_02132410.f8->f4 != 2) goto L_9524;
    if (r7->f88 != 0) {
        if (data_02132410.f14 != 0 && data_02132410.f8->f0 == 1) {
            UiObj_SetHitTestEnabled(r7->f88, 1);
        } else {
            UiObj_SetHitTestEnabled(r7->f88, 0);
        }
    }
    switch (func_0210a5f8(0)) {
    case 2:
        a->fc(1);
        func_0210a3b0(3);
        goto L_9524;
    case 3:
        if (data_0211e82c.b8 != data_02132410.f8->fa09) {
            data_0211e82c.b8 = data_02132410.f8->fa09;
            func_0210a3b0(0xa);
        }
        if (data_02132410.f14 != 0) goto L_9524;
        a->fc(1);
        goto L_92b8;
    case 7:
    case 8:
    case 9:
    case 10:
        func_0210a3b0(3);
        a->fc(1);
        goto L_92b8;
    case 4:
        func_0210a3b0(5);
        if (data_0211e82c.f4 == 9) {
            ItemMenu_DismissPanels(1, 1, a, r6, r7, r8, x2c);
            data_0211e82c.b8 = 0xff;
            goto L_a158;
        }
        Sound_PlayMenuEffect(8);
        ItemMenu_DismissPanels(0, 0, a, r6, r7, r8, 0);
        r4 = 1;
    L_942c:
        if (r6->f84.b2 != 0 && r7->f84.b2 != 0 && r8->f84.b2 != 0) {
            func_0210a3b0(6);
            a->fc(1);
            func_0210a3b0(0);
        } else {
            a->fc(r4);
            goto L_942c;
        }
        r4 = 1;
        WAITC(r4, func_0210a3c0() != 1)
        UiObj_ShowTree(r6);
        UiObj_ShowTree(r7);
        UiObj_ShowTree(r8);
        r4 = 1;
    L_94c8:
        if (r6->f84.b1 != 0 && r7->f84.b1 != 0 && r8->f84.b1 != 0) {
            func_0210a3b0(2);
            goto L_92b8;
        }
        a->fc(r4);
        goto L_94c8;
    default:
        a->fc(1);
        goto L_92b8;
    }
L_9524:
    if (r7->f84.b1 == 0) goto L_a148;
    r5 = Pad_GetPressed();
    sp0c = Pad_GetRepeat();
    inp = Touch_GetFlags();
    r4 = inp;
    switch (data_02132410.f8->f0) {
    case 1:
        r10 = -1;
        if (r4 & 2) {
            if (UiTextPanel_GetTouchStateById(0x4a) == 3) {
                r5 = 2;
            } else if (UiTextPanel_GetTouchStateById(0x49) == 3) {
                r5 = 0x100;
            }
        }
        if (r7->b8e != 0) r5 = 1;
        if (r4 & 5) {
            if (Touch_GetPos(&sp35, &sp34) != 0) {
                r10 = HitRects_FindAt((u8 *)r6 + 0xd4, sp35, sp34, 4);
                if (r10 != -1) {
                    r5 = 0;
                    sp0c = r5;
                }
            }
        }
        if ((r5 & 1) && data_02132410.f8->fa08 != 0) {
            r4 = *data_02132410.f8->fa0c;
            r10 = (u8)Inventory_GetOwnedCount(r4);
            sp38 = -1;
            r5 = 0;
            if (data_02132410.f8->f4 == 0) {
                s32 k = ItemMenu_CheckPurchase(r4, ItemMenu_GetBuyPrice(r4), r10);
                if (k == 1) {
                    sp38 = MenuText_OpenMessageWindow((s32)abs_0000c358, 1, 0xb, r5);
                } else if (k == 2) {
                    sp38 = MenuText_OpenMessageWindow((s32)abs_0000c35f, 1, 0xb, r5);
                }
            L_96a4:
                if (sp38 == -1) goto L_97f4;
                UiObj_SetHitTestEnabled(r7->f88, 0);
                r4 = 1;
                WAITC(r4, Obj_GetStateById(sp38) != 5)
                Obj_DestroyById(&sp38);
                UiObj_SetHitTestEnabled(r7->f88, 1);
                goto L_a148;
            } else if (data_02132410.f8->f4 == 1) {
                s32 k;
                u8 lv = Inventory_GetEquippedCount(r4);
                k = ItemMenu_CheckSale(r4, lv, r10);
                if (k == 1) {
                    sp38 = MenuText_OpenMessageWindow((s32)abs_0000c35a, 1, 0xb, r5);
                } else if (k == 2) {
                    sp38 = MenuText_OpenMessageWindow((s32)abs_0000c359, 1, 0xb, r5);
                } else if (k == 3) {
                    goto L_a148;
                }
                if (sp38 == -1) goto L_97f4;
                UiObj_SetHitTestEnabled(r7->f88, 0);
                r4 = 1;
                WAITC(r4, Obj_GetStateById(sp38) != 5)
                Obj_DestroyById(&sp38);
                UiObj_SetHitTestEnabled(r7->f88, 1);
                goto L_a148;
            } else if (data_02132410.f8->f4 == 2) {
                P *p = data_02132410.f8;
                if (p->rows[p->fa10][p->fa09] & 1) {
                    func_0210a3b0(8);
                    goto L_a148;
                }
            }
        L_97f4:
            Sound_PlayMenuEffect(1);
            if (data_02132410.f8->f4 == 0 || data_02132410.f8->f4 == 2) {
                s32 cnd;
                if (r4 != 0 && (u32)r4 < 0x19c) cnd = 1;
                else cnd = 0;
                if (cnd != 0) r5 = (s32)ItemData_GetRecord(r4);
                if (r5 != 0) {
                    if (((It *)r5)->b5 == 1) {
                        r5 = data_02132410.f14;
                        data_02132410.f14 = 0;
                        MenuText_ShowModalMessage(a, r7->f88, (s32)abs_0000c361, 1, 0, 0);
                        data_02132410.f14 = r5;
                    }
                }
            }
            data_02132410.f8->f0 = 3;
            {
                s16 *w = r7->f88;
                s32 u, v;
                if (w == 0) u = 0;
                else u = w[0x9e / 2] * (w[0xa6 / 2] + w[0xa4 / 2]) + (w[0xa8 / 2] + w[0xa2 / 2]);
                if (w == 0) v = 0;
                else v = w[0x9e / 2] * w[0xa6 / 2] + (w[0xa8 / 2] + w[0xa2 / 2]);
                ItemMenu_OpenQuantitySelector(r4, u - v);
            }
            UiObj_SetHitTestEnabled(r7->f88, 0);
            r7->b8c = 1;
            goto L_a148;
        }
        if (r5 & 2) {
            Sound_PlayMenuEffect(4);
            if (data_02132410.f8->f4 != 2) {
                ItemMenu_DismissPanels(0, 1, a, r6, r7, r8, x2c);
                goto L_a158;
            }
            func_0210a3b0(9);
            goto L_a148;
        }
        if (r10 != -1) {
            ItemMenu_MoveCategorySelection(1, r10);
            ItemMenu_SetItemCategory(r7, (u8)data_02132410.f8->fa10, 1);
            goto L_a148;
        }
        if (sp0c & 0x20) {
            ItemMenu_MoveCategorySelection(1, -1);
            ItemMenu_SetItemCategory(r7, (u8)data_02132410.f8->fa10, 1);
            goto L_a148;
        }
        if (sp0c & 0x10) {
            ItemMenu_MoveCategorySelection(0, -1);
            ItemMenu_SetItemCategory(r7, (u8)data_02132410.f8->fa10, 1);
            goto L_a148;
        }
        if (data_02132410.f8->f4 != 2 && (r5 & 0x200) && func_ov008_02138f5c() == 0) {
            func_ov008_02138f08(0);
            if (data_02132410.f0 != 0) {
                Sound_PlayMenuEffect(0x10);
                data_02132410.f0 = 0;
                MenuTransition_Start(8, a);
                ItemInfo_SetItem(*data_02132410.f8->fa0c);
            } else {
                Sound_PlayMenuEffect(0x10);
                data_02132410.f0 = 1;
                ItemInfo_RequestDetailView(0);
                ItemInfo_RequestItemTransition(*data_02132410.f8->fa0c, 1, a);
            }
            func_ov008_02138f08(1);
            goto L_a148;
        }
        if (data_02132410.f8->f4 == 2) goto L_a148;
        if ((r5 & 0x100) == 0 || *data_02132410.f8->fa0c == 0) goto L_a148;
        Sound_PlayMenuEffect(8);
        ItemMenu_DismissPanels(0, 0, a, r6, r7, r8, 0);
        r4 = 1;
    L_9b10:
        if (r6->f84.b2 == 0 || r7->f84.b2 == 0 || r8->f84.b2 == 0) {
            a->fc(r4);
            goto L_9b10;
        }
        func_ov008_02138e8c(*data_02132410.f8->fa0c);
        r11 = 0;
        r10 = 1;
        r5 = 0;
        goto L_9c0c;
    L_9b78:
        if (Pad_GetPressed() & 0x200) {
            if (func_ov008_02138f5c() == 0) {
                func_ov008_02138f08(r11);
                if (data_02132410.f0 != 0) {
                    Sound_PlayMenuEffect(0x10);
                    data_02132410.f0 = r5;
                    MenuTransition_Start(8, a);
                    ItemInfo_SetItem(*data_02132410.f8->fa0c);
                } else {
                    Sound_PlayMenuEffect(0x10);
                    data_02132410.f0 = r10;
                    ItemInfo_RequestDetailView(0);
                    ItemInfo_RequestItemTransition(*data_02132410.f8->fa0c, 1, a);
                }
                func_ov008_02138f08(1);
            }
        }
        a->fc(1);
    L_9c0c:
        if (func_ov008_02138edc() == 0) goto L_9b78;
        UiObj_ShowTree(r6);
        UiObj_ShowTree(r7);
        UiObj_ShowTree(r8);
        r4 = 1;
    L_9c34:
        if (r6->f84.b1 == 0 || r7->f84.b1 == 0 || r8->f84.b1 == 0) {
            a->fc(r4);
            goto L_9c34;
        }
        goto L_a148;
    case 3:
        if (ItemMenu_PollQuantitySelectorOpen() != 0) {
            data_02132410.f8->f0 = 2;
            UiTextPanel_SetNormalBrightnessById(0x49, 0);
        }
        goto L_a148;
    case 4:
        if (ItemMenu_PollQuantitySelectorClosed() != 0) {
            data_02132410.f8->f0 = 1;
            UiObj_SetHitTestEnabled(r7->f88);
        }
        goto L_a148;
    case 2:
        r10 = *data_02132410.f8->fa0c;
        r11 = ItemMenu_GetBuyPrice(r10);
        sp24 = ItemMenu_GetSellPrice(r10);
        sp20 = 0;
        if (r4 & 2) {
            if (UiTextPanel_GetTouchStateById(0x4a) == 3) {
                r5 = 2;
            } else if (ItemMenu_GetQuantityTouchRegion() == 0) {
                r5 = 1;
            }
        } else if (r4 & 0xc) {
            s32 v = ItemMenu_GetQuantityTouchRegion();
            if (v != 0 && v != -1) {
                if (v == 2) {
                    if (r4 & 4) {
                        r5 = 0x80;
                        sp0c = r5;
                    } else {
                        sp0c = 0x80;
                    }
                } else if (v == 1) {
                    if (r4 & 4) {
                        r5 = 0x40;
                        sp0c = r5;
                    } else {
                        sp0c = 0x40;
                    }
                }
            }
        }
        {
            s32 cnd;
            if (r10 != 0 && (u32)r10 < 0x19c) cnd = 1;
            else cnd = 0;
            if (cnd != 0) sp20 = ItemData_GetRecord(r10);
        }
        if (r5 & 1) {
            data_02132410.f8->f0 = 4;
            r5 = 0;
            UiTextPanel_SetNormalBrightnessById(0x49, 1);
            ItemMenu_RequestQuantitySelectorClose();
            Sound_PlayMenuEffect(1);
            if (data_02132410.f8->f4 == 0) {
                sp18 = r7->b8c;
                sp1c = -r11 * sp18;
                {
                    s32 cnd;
                    if (r10 != 0 && (u32)r10 < 0x19c) cnd = 1;
                    else cnd = 0;
                    if (cnd != 0) {
                        if (((It *)sp20)->b5 == 1) func_020f2088(r10, 0);
                    }
                }
                r5 = 1;
            } else if (data_02132410.f8->f4 == 1) {
                sp18 = -r7->b8c;
                sp1c = sp24 * -sp18;
            } else if (data_02132410.f8->f4 == 2) {
                func_0210a3b0(7);
                goto L_a148;
            }
            func_020e63cc(sp1c);
            r4 = 1;
            WAITC(r4, func_020e6448() == 0)
            Inventory_AdjustQuantity(*data_02132410.f8->fa0c, (s8)sp18);
            ItemMenu_SetItemCategory(r7, (u8)data_02132410.f8->fa10, 0);
            if (r5 != 0) func_0210a534(r10, 0);
            goto L_a148;
        }
        if (r5 & 2) {
            data_02132410.f8->f0 = 4;
            UiTextPanel_SetNormalBrightnessById(0x49, 1);
            ItemMenu_RequestQuantitySelectorClose();
            Sound_PlayMenuEffect(4);
            goto L_a148;
        }
        r4 = 0;
        sp14 = 0;
        sp10 = 0;
        if (data_02132410.f8->f4 == 0) {
            r10 = (u8)Inventory_GetOwnedCount(r10);
            goto L_9f9c;
        L_9f88:
            r4 = (u8)(r4 + 1);
            if (r4 + r10 == 0x63) goto L_9fb8;
        L_9f9c:
            lim = *(u32 *)((u8 *)func_020bd270() + 0x2000 + 0x5dc);
            if ((u32)((r4 + 1) * r11) <= lim) goto L_9f88;
        L_9fb8:
            if (sp20 != 0) {
                if (((It *)sp20)->b5 == 1) {
                    r4 = 1;
                    sp10 = r4;
                }
            }
        } else if (data_02132410.f8->f4 == 1) {
            r4 = (u8)(Inventory_GetOwnedCount(r10) - Inventory_GetEquippedCount(r10));
        } else if (data_02132410.f8->f4 == 2) {
            r4 = 1;
            sp10 = r4;
        }
        if (sp0c & 0x40) {
            s32 v = r7->b8c;
            sp14 = 1;
            if (v < r4) {
                r7->b8c = v + 1;
            } else if (r5 & 0x40) {
                r7->b8c = 1;
            } else {
                sp14 = 0;
            }
        } else if (sp0c & 0x80) {
            s32 v = r7->b8c;
            sp14 = 1;
            if (v > 1) {
                r7->b8c = v - 1;
            } else if (r5 & 0x80) {
                r7->b8c = r4;
            } else {
                sp14 = 0;
            }
        }
        if (sp0c & 0x10) {
            s32 v = r7->b8c;
            sp14 = 1;
            if (v + 10 <= r4) {
                r7->b8c = v + 10;
            } else if (v != r4) {
                r7->b8c = r4;
            } else if (r5 & 0x10) {
                r7->b8c = sp14;
            } else {
                sp14 = 0;
            }
        } else if (sp0c & 0x20) {
            s32 v = r7->b8c;
            sp14 = 1;
            if (v - 10 >= 1) {
                r7->b8c = v - 10;
            } else if (v != 1) {
                r7->b8c = sp14;
            } else if (r5 & 0x20) {
                r7->b8c = r4;
            } else {
                sp14 = 0;
            }
        }
        ItemMenu_SetQuantity(r7->b8c);
        if (sp14 != 0) {
            if (sp10 != 0) Sound_PlayMenuEffect(0xa);
            else Sound_PlayMenuExtEffect(1);
        }
        goto L_a148;
    default:
        goto L_a148;
    }
L_a148:
    a->fc(1);
    goto L_92b8;
L_a158:
    r4 = 1;
L_a15c:
    if (UiObj_TestRegistryAbsence(r6) == 0 || UiObj_TestRegistryAbsence(r7) == 0 || UiObj_TestRegistryAbsence(r8) == 0 || UiObj_TestRegistryAbsence(x2c) == 0) {
        a->fc(r4);
        goto L_a15c;
    }
    if (data_02132410.f8->f4 != 2) {
        if (data_02132410.f0 != 0) MenuTransition_Start(9, a);
        else MenuTransition_Start(6, a);
        func_ov008_02138db0();
    } else {
        func_0210a3b0(6);
        a->fc(1);
        func_0210a3b0(0);
    }
    if (flag == 0) return;
    SystemData_FreeTable(0xc);
}
