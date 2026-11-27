#include "types.h"

typedef struct {
    u8 pad[0x7c];
    u8 *contentWindow;
} ShopRecipeListChildAccess;

typedef struct {
    u8 pad[0x9e];
    s16 columnCount;
    u8 pada0[2];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
    u8 padaa[0x1a];
    u32 fc4;
} ShopRecipeListSelectionAccess;

typedef struct {
    u8 pad[0x24];
    u8 x[0x5c];
    u32 helpWindow;
    u32 pad84;
    ShopRecipeListSelectionAccess *list;
    u32 rowElements[0x1d];
    u8 x100[4];
} ShopRecipeGroupWindowAccess;

typedef struct { u8 pad[4]; s16 x; s16 y; u16 width; u16 height; } ShopRecipeLayoutRectAccess;
typedef struct { u16 h[8]; } ShopRecipeGroupTransitionConfig;

extern u8 *gShop;
extern const ShopRecipeGroupTransitionConfig gShopRecipeGroupListTransitions;
extern void Shop_DrawRecipeGroupRow(void);

extern void UiElements_SetTextBufferSlotBlockCount(void *a, u32 b);
extern u32 ItemMenu_GetSharedLayoutResource(void);
extern ShopRecipeLayoutRectAccess *UiElements_BuildFromLayout(void *a, u32 b, u32 c, void *d);
extern void UiObj_SetRect(ShopRecipeGroupWindowAccess *s, s32 a, s32 b, u32 c, u32 d);
extern u32 *UiElement_FindById(void *a, u32 b);
extern void UiObj_SetHitTestEnabled(ShopRecipeListSelectionAccess *x, u32 a);
extern void UiList_SetItemDrawCallback(ShopRecipeListSelectionAccess *x, void *f);
extern void UiList_InitHitRects(ShopRecipeListSelectionAccess *x, void *a, u32 b, u32 c);
extern void UiObj_ConfigureTransitions(ShopRecipeGroupWindowAccess *s, ShopRecipeGroupTransitionConfig *t);
extern void UiObj_ShowTree(ShopRecipeGroupWindowAccess *s);
extern void Sound_PlayMenuEffect(u32 a);
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 Pad_GetHeld(void);
extern u32 Touch_GetFlags(void);
extern void UiList_HandleInput(ShopRecipeListSelectionAccess *x, u32 a, u32 b, u32 c, u32 d);
extern void Shop_RequestRecipeGroupHelpRefresh(u32 a);
extern void Shop_SetPreviewRecipeGroup(u32 a);
extern u32 SaveData_GetFlag(u32 a);
extern void UiTextPanel_SetGroupOffset(u32 a, u32 b, u32 c);
extern void UiTextPanel_Show(u32 a, u32 b, u32 c, u32 d);
extern void UiTextPanel_SetNormalBrightnessById(u32 a, u32 b);
extern void HitRects_Register(void *a);
extern void HitRects_Unregister(void *a);
extern void UiTextPanel_HideById(u32 a);
extern u32 Stub_ReturnZero(ShopRecipeGroupWindowAccess *s, u32 a);

#define G gShop

u32 Shop_HandleRecipeGroupListMessage(ShopRecipeGroupWindowAccess *window, u32 *message)
{
    ShopRecipeLayoutRectAccess *layoutRecord;
    ShopRecipeGroupTransitionConfig transitions;
    u32 layoutHandle;
    u8 *contentWindow;
    u32 listItemIndex;

    switch (message[0]) {
    case 1:
        if (window != 0) {
            UiElements_SetTextBufferSlotBlockCount(window->x, 0x1e);
        }
        layoutHandle = ItemMenu_GetSharedLayoutResource();
        if (window == 0) {
            layoutRecord = 0;
        } else {
            layoutRecord = UiElements_BuildFromLayout(window->x, layoutHandle, 9, window);
        }
        UiObj_SetRect(window, layoutRecord->x, layoutRecord->y, layoutRecord->width, layoutRecord->height);
        window->list = (ShopRecipeListSelectionAccess *)UiElement_FindById(window->x, 10)[5];
        if (window->list != 0) {
            window->list->fc4 |= 0x40;
        }
        UiObj_SetHitTestEnabled(window->list, 0);
        if (window->list != 0) {
            contentWindow = ((ShopRecipeListChildAccess *)window->list)->contentWindow;
        } else {
            contentWindow = 0;
        }
        window->rowElements[0] = (u32)UiElement_FindById(contentWindow + 0x24, 0);
        window->rowElements[1] = (u32)UiElement_FindById(contentWindow + 0x24, 4);
        window->rowElements[2] = (u32)UiElement_FindById(contentWindow + 0x24, 7);
        window->rowElements[3] = (u32)UiElement_FindById(contentWindow + 0x24, 6);
        window->rowElements[4] = (u32)UiElement_FindById(contentWindow + 0x24, 0xb);
        window->rowElements[5] = (u32)UiElement_FindById(contentWindow + 0x24, 0xc);
        window->rowElements[6] = (u32)UiElement_FindById(contentWindow + 0x24, 0xd);
        window->rowElements[7] = (u32)UiElement_FindById(contentWindow + 0x24, 0xe);
        window->rowElements[8] = (u32)UiElement_FindById(contentWindow + 0x24, 0xf);
        window->rowElements[9] = (u32)UiElement_FindById(contentWindow + 0x24, 0x11);
        window->rowElements[10] = (u32)UiElement_FindById(contentWindow + 0x24, 0x12);
        window->rowElements[11] = (u32)UiElement_FindById(contentWindow + 0x24, 0x13);
        window->rowElements[12] = (u32)UiElement_FindById(contentWindow + 0x24, 0x14);
        window->rowElements[13] = (u32)UiElement_FindById(contentWindow + 0x24, 0x15);
        window->rowElements[14] = (u32)UiElement_FindById(contentWindow + 0x24, 0x17);
        window->rowElements[15] = (u32)UiElement_FindById(contentWindow + 0x24, 0x18);
        window->rowElements[16] = (u32)UiElement_FindById(contentWindow + 0x24, 0x19);
        window->rowElements[17] = (u32)UiElement_FindById(contentWindow + 0x24, 0x1a);
        window->rowElements[18] = (u32)UiElement_FindById(contentWindow + 0x24, 0x1b);
        window->rowElements[19] = (u32)UiElement_FindById(contentWindow + 0x24, 0x1d);
        window->rowElements[20] = (u32)UiElement_FindById(contentWindow + 0x24, 0x1e);
        window->rowElements[21] = (u32)UiElement_FindById(contentWindow + 0x24, 0x1f);
        window->rowElements[22] = (u32)UiElement_FindById(contentWindow + 0x24, 0x20);
        window->rowElements[23] = (u32)UiElement_FindById(contentWindow + 0x24, 0x21);
        window->rowElements[24] = (u32)UiElement_FindById(contentWindow + 0x24, 0x23);
        window->rowElements[25] = (u32)UiElement_FindById(contentWindow + 0x24, 0x24);
        window->rowElements[26] = (u32)UiElement_FindById(contentWindow + 0x24, 0x25);
        window->rowElements[27] = (u32)UiElement_FindById(contentWindow + 0x24, 0x26);
        window->rowElements[28] = (u32)UiElement_FindById(contentWindow + 0x24, 0x27);
        UiList_SetItemDrawCallback(window->list, Shop_DrawRecipeGroupRow);
        UiList_InitHitRects(window->list, window->x100, 0xffff, 0);
        if (window->list != 0) {
            ((u8 *)window->list)[0xbf] = 0x4a;
        }
        transitions = gShopRecipeGroupListTransitions;
        UiObj_ConfigureTransitions(window, &transitions);
        UiObj_ShowTree(window);
        Sound_PlayMenuEffect(0xc);
        break;
    case 12:
        G[0x1717] = 0;
        {
            ShopRecipeListSelectionAccess *list = window->list;
            u32 pressedKeys = Pad_GetPressed();
            u32 repeatKeys = Pad_GetRepeat();
            u32 heldKeys = Pad_GetHeld();
            UiList_HandleInput(list, pressedKeys, repeatKeys, heldKeys, Touch_GetFlags());
        }
        break;
    case 13:
        switch (message[1]) {
        case 0x8000:
            if (window->list == 0) {
                listItemIndex = 0;
            } else {
                listItemIndex = window->list->columnCount * (window->list->ha6 + window->list->ha4) + (window->list->ha8 + window->list->ha2);
            }
            G[0x1715] = listItemIndex;
            if (window->list == 0) {
                listItemIndex = 0;
            } else {
                listItemIndex = window->list->columnCount * window->list->ha6 + (window->list->ha8 + window->list->ha2);
            }
            G[0x1716] = listItemIndex;
            *(u16 *)(G + 0x1718) = *(u16 *)(G + G[0x1715] * 0x30 + 0x334);
            Shop_RequestRecipeGroupHelpRefresh(window->helpWindow);
            Shop_SetPreviewRecipeGroup(*(u16 *)(G + 0x1718));
            Sound_PlayMenuEffect(8);
            break;
        case 0x8001:
            if (window->list == 0) {
                listItemIndex = 0;
            } else {
                listItemIndex = window->list->columnCount * (window->list->ha6 + window->list->ha4) + (window->list->ha8 + window->list->ha2);
            }
            if (*(u16 *)(G + 0x18bc) == *(u16 *)(G + (u8)listItemIndex * 0x30 + 0x334)) {
                Sound_PlayMenuEffect(0xa);
            } else {
                Sound_PlayMenuEffect(1);
                *(u32 *)G = 1;
            }
            break;
        case 0x8002:
            if (SaveData_GetFlag(0x30) != 0 || G[0x18b2] != 0) {
                G[0x1717] = 1;
                Sound_PlayMenuEffect(4);
            } else {
                Sound_PlayMenuEffect(0xa);
            }
            break;
        }
        break;
    case 3:
        UiTextPanel_SetGroupOffset(2, 0, 0xad);
        UiTextPanel_Show(0, 0x4a, 0x23de, 0);
        break;
    case 8:
        if (SaveData_GetFlag(0x30) == 0 && G[0x18b2] == 0) {
            UiTextPanel_SetNormalBrightnessById(0x4a, 0);
        } else {
            UiTextPanel_SetNormalBrightnessById(0x4a, 1);
        }
        break;
    case 5:
        HitRects_Register(window->x100);
        break;
    case 4:
        HitRects_Unregister(window->x100);
        UiTextPanel_HideById(0x4a);
        break;
    case 6:
        *(u16 *)(G + 0x18bc) = 0;
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
