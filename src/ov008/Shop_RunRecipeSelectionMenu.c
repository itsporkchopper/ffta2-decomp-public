#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#include "types.h"

typedef struct {
    u8 pad[0xc];
    void (*cb)(u32 a);
} Obj;

typedef struct {
    u8 pad[0x80];
    u32 w80;
    u32 pad84;
    u32 w88;
} W;

typedef struct {
    u8 pad[0x84];
    u8 f84_0 : 1;
    u8 pad85[0x47];
    u16 hcc;
} V;

typedef struct {
    u8 pad[0x7c];
    u32 w7c;
    u32 w80;
} V2;

typedef struct {
    u8 type;
    u8 pad1;
    u16 h2;
    u16 h4;
    u16 h6;
} Ev;

typedef struct {
    u16 id;
    u16 pad;
    u32 w4;
    s32 k[10];
} Ent;

typedef struct {
    u32 state;
    u8 pad4[0x1714 - 4];
    u8 n1714, selected1715, pad1716, flag1717;
    u8 pad1718[0x18b2 - 0x1718];
    u8 flag18b2, n18b3, selected18b4;
    s8 group18b5;
    u8 groups18b6[3];
    u8 pad18b9;
    u16 pending18ba, previous18bc, pad18be;
} D;
extern D *gShop;
#define G ((u8 *)gShop)
#define ENT(i) ((Ent *)(G + 0x334))[i]

extern s32 Msg_LoadGroup(u32 a, s32 b, u32 c);
extern u32 func_02084a08(void);
extern u32 Sound_HasCommonBank(u32 a);
extern void Sound_RequestCommonBanks(u32 a);
extern u32 Sound_FinishCommonBankLoads(u32 a);
extern u8 *ResourceHeap_Alloc(u32 a, u32 b);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern W *UiObj_Create(u32 a, u32 b, void *fn, u32 d);
extern void Shop_BuildRecipeGroupList(W *w);
extern u32 SaveData_GetFlag(u32 a);
extern void MenuTransition_Start(u32 a, Obj *o);
extern void Shop_SetPreviewRecipeGroup(u32 a);
extern void MenuText_ShowModalMessage(Obj *o, u32 a, u32 b, u32 c, u32 d, u32 e);
extern void UiObj_SetHitTestEnabled(u32 a, u32 b);
extern u32 UiObj_TestRegistryAbsence(void *p);
extern void UiObj_RequestDestroy(void *p);
extern void Shop_BeginSubDisplayPreviewTransition(u32 a);
extern u32 Shop_IsPreviewScrollStopped(void);
extern void Shop_BuildRecipeIngredientChoices(void);
extern void func_0210cc20(u32 a);
extern void func_0210ce48(void *p, u32 a);
extern void func_0210ce64(void *p, u32 a);
extern u32 func_02107120(void);
extern void *ItemSelect_CreateWindow(u32 a, void *p);
extern void Shop_UpdateRecipeIngredientSelectability(void *p);
extern void func_0210cd6c(void *p, u32 a);
extern u32 func_0210cc30(void *p);
extern void Shop_SetPreviewIngredientSlot(s32 a);
extern u32 ItemSelect_TryConsumeResult(void *p, void *ev);
extern void Shop_RequestWindowDestroyAndWait(void **p, Obj *o);
extern u32 Shop_CloseItemSelector(Obj *o, void *h);
extern void Shop_UpdateRecipeSelectionTextBrightness(void);
extern u32 Shop_GetPreviewIngredientBySlot(u32 a);
extern void Shop_SetPreviewIngredient(void *p, u32 a);
extern u32 MenuText_OpenMessageWindow(u32 a, u32 b, u32 c, u32 d);
extern u32 Shop_WaitForChoiceConfirmation(Obj *o, u32 h);
extern u32 Obj_GetStateById(u32 h);
extern void Obj_DestroyById(u32 *h);
extern void SaveData_SetFlag(u32 a, u32 b);
extern void func_02101ba0(u32 a);
extern void func_02101bb0(u32 a);
extern void ItemInfo_SetItem(u32 a);
extern void func_020f2088(u32 a, u32 b);
extern void func_0210a534(u32 a, u32 b);
extern void Shop_RequestSelectedIngredientDecrements(void);
extern u32 func_0204bb00(u32 a, u32 b);
extern void Text_SetPrimaryArgument(u32 a);
extern void Sound_PlayMenuExtEffect(u32 a);
extern void func_020535b4(u32 h, u32 a, u32 b);
extern void func_02053e10(u32 h, u32 a);
extern V *ItemMenu_CreateHelpPanel(void);
extern V2 *func_02108430(void);
extern void UiObj_ShowTree(void *p);
extern u32 func_02101b84(void);
extern void func_0204bce8(u32 a);
extern u32 Touch_GetFlags(void);
extern u32 Pad_GetPressed(void);
extern u32 UiTextPanel_GetTouchStateById(u32 a);
extern void Sound_PlayMenuEffect(u32 a);
extern void MsgGroup_Unload(u32 a);
extern void Sound_UnloadCommonBanks(u32 a);
extern void Shop_RunRecipeMenuExitSequence(Obj *o);
extern void ResourceHeap_Free(u32 a, u8 *p);
extern void Shop_HandleRecipeGroupListMessage(void);
extern void Shop_HandleRecipeGroupHelpMessage(void);
extern void Shop_HandleRecipeSelectionTextMessage(void);

void Shop_RunRecipeSelectionMenu(Obj *o, void *b, s32 i, void *a)
{
    u8 buf[0x88];
    void *p40;
    Ev ev;
    u32 h34;
    u32 h30;
    u32 h2c;
    u32 sp14;
    u32 sp10;
    u32 sp0c;
    u32 sp08;
    s32 j;
    s32 t;
    u32 x;
    u32 y;
    u32 flag;
    V2 *v2;
    u32 r10;

    sp10 = 0;
    sp14 = 1;
    p40 = (void *)sp10;
    Msg_LoadGroup(5, 0x35, 1);
    a = (void *)1;
    goto c0;
b0:
    o->cb((u32)a);
c0:
    if (func_02084a08() == 0) goto b0;
    if (Sound_HasCommonBank(8) == 0) {
        sp10 = 1;
        Sound_RequestCommonBanks(8);
        i = 1;
        a = (void *)8;
        goto c1;
b1:
        o->cb(i);
c1:
        if (Sound_FinishCommonBankLoads((u32)a) == 0) goto b1;
    }
    gShop = (D *)ResourceHeap_Alloc(4, 0x18c0);
    MI_CpuFill8(G, 0, 0x18c0);
top:
    a = UiObj_Create(0, 0x244, Shop_HandleRecipeGroupListMessage, 0);
    b = UiObj_Create(0, 0x94, Shop_HandleRecipeGroupHelpMessage, 0);
    ((W *)a)->w80 = (u32)b;
    Shop_BuildRecipeGroupList((W *)a);
    if (SaveData_GetFlag(0x30) == 0 && gShop->flag18b2 == 0) {
        flag = 1;
        i = 0;
        goto c2;
b2:
        j = 0;
        goto c3;
b3:
        if (*(s32 *)(G + i * 0x30 + j * 4 + 0x33c) == 2) {
            flag = 0;
            goto d3;
        }
        j++;
c3:
        if (j < 10) goto b3;
d3:
        if (j < 10) goto e2;
        i++;
c2:
        if (i < ((volatile D *)gShop)->n1714) goto b2;
e2:
        if (flag != 0) {
            gShop->flag18b2 = 1;
        }
    }
    if (sp14 != 0) {
        sp14 = 0;
        MenuTransition_Start(10, o);
    } else {
        Shop_SetPreviewRecipeGroup(ENT(gShop->selected1715).id);
    }
    if (SaveData_GetFlag(0x45) == 0) {
        o->cb(10);
        MenuText_ShowModalMessage(o, ((W *)a)->w88, 0xc362, 1, 0, 0);
        o->cb(10);
    }
    UiObj_SetHitTestEnabled(((W *)a)->w88, 1);
loopA:
    sp0c = 1;
    if (UiObj_TestRegistryAbsence(a) != 0 && UiObj_TestRegistryAbsence(b) != 0) goto done;
    if (SaveData_GetFlag(0x30) != 0 || gShop->flag18b2 != 0) {
        if (gShop->flag1717 != 0) {
            UiObj_RequestDestroy(a);
            UiObj_RequestDestroy(b);
        }
    }
    if (gShop->state != 1) goto waitA;
    sp08 = 1;
    UiObj_RequestDestroy(a);
    UiObj_RequestDestroy(b);
    do {
        o->cb(1);
    } while (UiObj_TestRegistryAbsence(a) == 0 || UiObj_TestRegistryAbsence(b) == 0);
    Shop_BeginSubDisplayPreviewTransition(1);
c5:
    if (Shop_IsPreviewScrollStopped() == 0) {
        o->cb(1);
        goto c5;
    }
    gShop->selected18b4 = 0;
    gShop->group18b5 = 0;
    Shop_BuildRecipeIngredientChoices();
    func_0210cc20(0);
    MI_CpuFill8(buf, 0, 0x88);
    i = 0;
    goto c6;
b6:
    t = i + 1;
    if (gShop->groups18b6[0] != t && gShop->groups18b6[1] != t && gShop->groups18b6[2] != t) {
        func_0210ce64(buf, (u8)t);
    } else {
        func_0210ce48(buf, (u8)t);
    }
    i++;
c6:
    if (i < 8) goto b6;
    *(u16 *)buf = gShop->groups18b6[0];
    *(u16 *)(buf + 2) = 0;
    a = ItemSelect_CreateWindow(func_02107120(), buf);
    Shop_UpdateRecipeIngredientSelectability(a);
    func_0210cd6c(a, 0);
    if (p40 == 0) {
        p40 = UiObj_Create(0, 0x88, Shop_HandleRecipeSelectionTextMessage, 0);
    }
    goto c7;
b7:
    o->cb(1);
c7:
    if (func_0210cc30(a) == 0) goto b7;
    func_0210cd6c(a, 0);
    Shop_SetPreviewIngredientSlot(gShop->group18b5);
    if (SaveData_GetFlag(0x45) == 0) {
        o->cb(10);
        MenuText_ShowModalMessage(o, 0, 0xc363, 1, 0, 0);
        o->cb(10);
    }
    func_0210cd6c(a, 1);
mainloop:
    if (gShop->state == 0) {
        Shop_RequestWindowDestroyAndWait(&p40, o);
        goto restart;
    }
    r10 = 0;
    if (ItemSelect_TryConsumeResult(a, &ev) != 0) {
        switch (ev.type) {
        case 1:
            Shop_SetPreviewIngredient(a, *(u16 *)(G + 0x1700 + 0x1a + gShop->selected18b4 * 2));
            if (sp08 != 0 && SaveData_GetFlag(0x45) == 0) {
                sp08 = r10;
                func_0210cd6c(a, r10);
                o->cb(0x1e);
                MenuText_ShowModalMessage(o, r10, 0xc365, 1, r10, r10);
                o->cb(10);
                func_0210cd6c(a, 1);
            }
            r10 = 1;
            break;
        case 2:
            if (Shop_GetPreviewIngredientBySlot(r10) == 0 && Shop_GetPreviewIngredientBySlot(1) == 0 && Shop_GetPreviewIngredientBySlot(2) == 0) {
                gShop->state = r10;
                func_0210cd6c(a, r10);
                break;
            }
            func_0210cd6c(a, 0);
            h34 = MenuText_OpenMessageWindow(0xc364, 1, 0, 0);
            if (Shop_WaitForChoiceConfirmation(o, h34) != 0) {
                gShop->state = 0;
            }
            goto c8;
b8:
            o->cb(1);
c8:
            if (Obj_GetStateById(h34) != 5) goto b8;
            Obj_DestroyById(&h34);
            func_0210cd6c(a, 1);
            break;
        case 3:
            if (ev.h2 == gShop->groups18b6[0]) {
                gShop->group18b5 = r10;
            } else if (ev.h2 == gShop->groups18b6[1]) {
                gShop->group18b5 = 1;
            } else if (ev.h2 == gShop->groups18b6[2]) {
                gShop->group18b5 = 2;
            }
            Shop_BuildRecipeIngredientChoices();
            Shop_SetPreviewIngredientSlot(gShop->group18b5);
            Shop_UpdateRecipeIngredientSelectability(a);
            gShop->selected18b4 = 0;
            i = 0;
            goto c15;
b15:
            if (ev.h4 == *(u16 *)(G + 0x1700 + 0x1a + i * 2)) {
                gShop->selected18b4 = i;
                break;
            }
            i++;
c15:
            if (i < ((volatile D *)gShop)->n18b3) goto b15;
            i = 0;
            break;
        case 4:
            i = r10;
            goto c16;
b16:
            if (ev.h4 == *(u16 *)(G + 0x1700 + 0x1a + i * 2)) {
                gShop->selected18b4 = i;
                break;
            }
            i++;
c16:
            if (i < ((volatile D *)gShop)->n18b3) goto b16;
            i = 0;
            break;
        }
    } else {
        x = Touch_GetFlags();
        y = Pad_GetPressed();
        if (x & 2) {
            if (UiTextPanel_GetTouchStateById(0x4b) == 3) {
                y = 0x800;
            }
        }
        if (y & 0x800) {
            Shop_SetPreviewIngredient(a, 0);
        }
    }
    Shop_UpdateRecipeSelectionTextBrightness();
    if (gShop->pending18ba == 0) {
        sp0c = 1;
        goto endloop;
    }
    i = 0;
    t = *(u16 *)(G + 0x1700 + 0x1a + gShop->selected18b4 * 2);
    if (sp0c == 0 && r10 != 0) {
        if (t == Shop_GetPreviewIngredientBySlot(i) || t == Shop_GetPreviewIngredientBySlot(1) || t == Shop_GetPreviewIngredientBySlot(2)) {
            sp0c = 1;
        }
    }
    if (sp0c != 0) {
        func_0210cd6c(a, 0);
        o->cb(10);
        h30 = MenuText_OpenMessageWindow(0xc35d, 1, 0, 0);
        i = Shop_WaitForChoiceConfirmation(o, h30);
        goto c9;
b9:
        o->cb(1);
c9:
        if (Obj_GetStateById(h30) != 5) goto b9;
        Obj_DestroyById(&h30);
        func_0210cd6c(a, 1);
        sp0c = 0;
    }
    if (i != 0) {
        i = 0;
        func_0210cd6c(a, i);
        SaveData_SetFlag(0x45, 1);
        Shop_RequestWindowDestroyAndWait(&p40, o);
        a = (void *)Shop_CloseItemSelector(o, a);
        func_02101ba0(1);
        func_02101bb0(i);
        ItemInfo_SetItem(gShop->pending18ba);
        MenuTransition_Start(0xc, (Obj *)i);
        o->cb(0x3c);
        func_02101ba0(i);
        func_020f2088(gShop->pending18ba, 1);
        func_0210a534(gShop->pending18ba, 1);
        Shop_RequestSelectedIngredientDecrements();
        if (gShop->pending18ba == 0xe5 || gShop->pending18ba == 0xe3) {
            SaveData_SetFlag(0x2b, 1);
        }
        goto c10;
b10:
        o->cb(1);
c10:
        if (func_0204bb00(gShop->pending18ba, 0) == 0) goto b10;
        Text_SetPrimaryArgument(gShop->pending18ba);
        Sound_PlayMenuExtEffect(0);
        h2c = MenuText_OpenMessageWindow(0xc35e, 0, -1, 0);
        func_020535b4(h2c, 0, -0x20);
        func_02053e10(h2c, 1);
        goto c11;
b11:
        o->cb(1);
c11:
        if (Obj_GetStateById(h2c) != 2) goto b11;
        b = ItemMenu_CreateHelpPanel();
        ((V *)b)->f84_0 = 1;
        ((V *)b)->hcc = gShop->pending18ba;
        v2 = func_02108430();
        *(u32 *)((u8 *)b + 0x80) = (u32)v2;
        v2->w7c = (u32)b;
        UiObj_ShowTree(b);
        goto c12;
b12:
        o->cb(1);
c12:
        if (func_02101b84() == 0) goto b12;
        func_02053e10(h2c, 0);
        for (;;) {
            if (Obj_GetStateById(h2c) == 5) {
                func_0204bce8(0);
                Obj_DestroyById(&h2c);
                UiObj_RequestDestroy(b);
                UiObj_RequestDestroy(v2);
                goto c13;
b13:
                o->cb(1);
c13:
                if (UiObj_TestRegistryAbsence(b) == 0 || UiObj_TestRegistryAbsence(v2) == 0) goto b13;
                b = 0;
                break;
            }
            x = Touch_GetFlags();
            y = Pad_GetPressed();
            if (x & 2) {
                if (UiTextPanel_GetTouchStateById(0x49) == 3) {
                    y = 0x100;
                }
            }
            if (y & 0x300) {
                Sound_PlayMenuEffect(0x10);
                if (i == 0) {
                    i = 1;
                    MenuTransition_Start(7, o);
                } else {
                    i = 0;
                    MenuTransition_Start(8, o);
                }
            }
            o->cb(1);
        }
        if (i == 0) {
            MenuTransition_Start(0xd, o);
        } else {
            MenuTransition_Start(0xe, o);
        }
        gShop->flag18b2 = 1;
        gShop->state = 0;
        gShop->previous18bc = ENT(gShop->selected1715).id;
        gShop->pending18ba = 0;
    }
endloop:
    o->cb(1);
    goto mainloop;
restart:
    Shop_BeginSubDisplayPreviewTransition(0);
    Shop_CloseItemSelector(o, a);
c14:
    if (Shop_IsPreviewScrollStopped() != 0) goto top;
    o->cb(1);
    goto c14;
waitA:
    o->cb(1);
    goto loopA;
done:
    MsgGroup_Unload(0x35);
    if (sp10 != 0) {
        Sound_UnloadCommonBanks(8);
    }
    MenuTransition_Start(0xb, o);
    Shop_RunRecipeMenuExitSequence(o);
    ResourceHeap_Free(4, G);
    gShop = 0;
}
