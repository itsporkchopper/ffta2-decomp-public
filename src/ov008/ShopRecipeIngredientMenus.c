#include "ui_transition_preset.h"
#include "item_data.h"

const UiTransitionPreset gShopRecipeSelectionTextTransitions = {{
    {6, 128, 0, 0, 0},
    {6, 128, 0, 0, 0},
}};


extern void UiObj_ConfigureTransitions(void *object, void *transitions);
extern void UiObj_ShowTree(void *object);
extern u32 Stub_ReturnZero(void *object, u32 unused);
extern u32 Unit_ResolveSelector(u32 selector);
extern u32 Unit_GetFaceTextureId(u32 unitAddress);
extern s32 Obj_GetStateById(s32 windowId);
extern u32 Obj_GetChoiceIndexById(s32 windowId);
extern void Obj_RequestCloseById(s32 windowId);

extern BOOL Shop_HasSelectedPreviewIngredient(void);
extern void UiTextPanel_SetNormalBrightnessById(u32 panelId, u32 normalBrightnessEnabled);

void Shop_UpdateRecipeSelectionTextBrightness(void)
{
    if (Shop_HasSelectedPreviewIngredient()) {
        UiTextPanel_SetNormalBrightnessById(0x4b, 1);
    } else {
        UiTextPanel_SetNormalBrightnessById(0x4b, 0);
    }
}

extern void UiTextPanel_Show(u32 groupSelector, u32 panelId, u32 messageId, u32 verticalSlotIndex);
extern void UiTextPanel_HideById(u32 panelId);


u32 Shop_HandleRecipeSelectionTextMessage(u32 windowAddress, u32 *message)
{
    UiTransitionPreset t;
    switch (*message) {
    case 1:
        t = gShopRecipeSelectionTextTransitions;
        UiObj_ConfigureTransitions((void *)windowAddress, &t);
        UiObj_ShowTree((void *)windowAddress);
        break;
    case 3:
        UiTextPanel_Show(1, 0x4b, 0x23c8, 0);
        Shop_UpdateRecipeSelectionTextBrightness();
        break;
    case 4:
        UiTextPanel_HideById(0x4b);
        break;
    default:
        return Stub_ReturnZero((void *)windowAddress, 0);
    }
    return 0;
}

extern void UiObj_RequestDestroy(void *object);
extern BOOL UiObj_TestRegistryAbsence(void *targetAddress);

typedef struct { u32 a; u32 b; u32 c; void (*cb)(u32); } ShopRecipeMenuTaskContext;

void Shop_RequestWindowDestroyAndWait(void **windowInOut, ShopRecipeMenuTaskContext *task)
{
    void *window = *windowInOut;
    if (window == 0) {
        return;
    }
    UiObj_RequestDestroy(window);
    do {
        task->cb(1);
    } while (UiObj_TestRegistryAbsence(window) == 0);
    *windowInOut = 0;
}

void Shop_SortRecipeIngredientIds(u16 *sortedIngredientIdsOut, u16 *ingredientIds)
{
    u32 c = ingredientIds[2];
    u32 a, b;
    if (c == 0) {
        sortedIngredientIdsOut[2] = 0;
        b = ingredientIds[1];
        a = ingredientIds[0];
        if (a < b) {
            sortedIngredientIdsOut[0] = a;
            c = ingredientIds[1];
        } else {
            sortedIngredientIdsOut[0] = b;
            c = ingredientIds[0];
        }
        sortedIngredientIdsOut[1] = c;
        return;
    }
    b = ingredientIds[1];
    a = ingredientIds[0];
    if (a < b && b < c) {
        sortedIngredientIdsOut[0] = a; sortedIngredientIdsOut[1] = ingredientIds[1]; sortedIngredientIdsOut[2] = ingredientIds[2];
        return;
    }
    if (a < c && c < b) {
        sortedIngredientIdsOut[0] = a; sortedIngredientIdsOut[1] = ingredientIds[2]; sortedIngredientIdsOut[2] = ingredientIds[1];
        return;
    }
    if (b < a && a < c) {
        sortedIngredientIdsOut[0] = b; sortedIngredientIdsOut[1] = ingredientIds[0]; sortedIngredientIdsOut[2] = ingredientIds[2];
        return;
    }
    if (b < c && c < a) {
        sortedIngredientIdsOut[0] = b; sortedIngredientIdsOut[1] = ingredientIds[2]; sortedIngredientIdsOut[2] = ingredientIds[0];
        return;
    }
    if (c < a && a < b) {
        sortedIngredientIdsOut[0] = c; sortedIngredientIdsOut[1] = ingredientIds[0]; sortedIngredientIdsOut[2] = ingredientIds[1];
        return;
    }
    if (c < b && b < a) {
        sortedIngredientIdsOut[0] = c; sortedIngredientIdsOut[1] = ingredientIds[1]; sortedIngredientIdsOut[2] = ingredientIds[0];
    }
}

#pragma push
#pragma opt_lifetimes off

typedef struct { u8 pad[3]; s8 f3; } ShopRecipeIngredientCategoryView;
typedef struct { u8 pad[4]; u16 f4; } ShopRecipeIngredientChoiceEntry;
typedef struct { ShopRecipeIngredientChoiceEntry *h; u8 pad[0x2c]; } ShopRecipeIngredientChoiceGroup;

extern u8 *gShop;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void ItemMenu_SortItemIds(void *p, u32 n);

#define G gShop

void Shop_BuildRecipeIngredientChoices(void)
{
    u16 t[3];
    u16 *tp; s32 i; u32 n;
    MI_CpuFill8(G + 0x171a, 0, 0x198);
    G[0x18b3] = 0;
    Shop_SortRecipeIngredientIds(t, (u16 *)ItemRecipe_GetData(((ShopRecipeIngredientChoiceGroup *)(G + 0x338))[G[0x1715]].h->f4));
    i = n = 0;
    G[0x18b6] = n;
    G[0x18b7] = n;
    G[0x18b8] = n;
    tp = t;
    goto c1;
b1:
    if (tp[i] != 0) {
        G[0x18b6 + n] = SystemData_GetExtendedItemRecord(tp[i])->unk_04;
        n = (u8)(n + 1);
    }
    i++;
c1:
    if (i < 3) goto b1;
    i = 0;
    goto c2;
b2:
    {
        ExtendedItemRecord *k = SystemData_GetExtendedItemRecord(i + 0x1af);
        ShopRecipeIngredientCategoryView *e = ((ShopRecipeIngredientCategoryView **)(G + 4))[i];
        if (k->unk_04 == G[0x18b6 + G[0x18b5]] && e != 0 && e->f3 != 0) {
            *(u16 *)(G + 0x171a + G[0x18b3] * 2) = i + 0x1af;
            G[0x18b3]++;
        }
    }
    i++;
c2:
    if (i < 0xcc) goto b2;
    ItemMenu_SortItemIds(G + 0x171a, G[0x18b3]);
}

#pragma opt_lifetimes reset

#undef G
#pragma pop

u32 Shop_WaitForChoiceConfirmation(ShopRecipeMenuTaskContext *task, u32 windowId)
{
    for (;;) {
        u32 windowState = Obj_GetStateById(windowId);
        switch (windowState) {
        case 7:
            return Obj_GetChoiceIndexById(windowId) == 0;
        case 9:
            return 0;
        default:
            break;
        }
        task->cb(1);
    }
}

#pragma push
#pragma opt_strength_reduction off

typedef struct { u8 pad[4]; u16 f4; } ShopRecipeSelectableIngredientView;
typedef struct { u32 f0; u32 *f4; s32 k[10]; } ShopRecipeSelectableGroupView;

extern void ItemSelect_SetItemSelectable(u32 selectorWindow, u32 itemId, u32 selectable);

#define G gShop

void Shop_UpdateRecipeIngredientSelectability(u32 itemSelector)
{
    s32 i;
    s32 j;
    ShopRecipeSelectableGroupView *s;
    ItemRecipeData *recipe;
    s32 v;
    s = (ShopRecipeSelectableGroupView *)((u8 *)(G + 0x334) + G[0x1715] * 0x30);
    i = 0;
    goto c1;
b1:
    ItemSelect_SetItemSelectable(itemSelector, *(u16 *)(G + 0x171a + i * 2), 0);
    i++;
c1:
    if (i < G[0x18b3]) goto b1;
    j = 0;
    goto c2;
b2:
    v = s->k[j];
    if (v != 1 && v != 2) goto n2;
    {
        switch (j) {
        case 0: recipe = ItemRecipe_GetData(((ShopRecipeGroupData *)s->f4)->entries[0].itemId); break;
        case 1: recipe = ItemRecipe_GetData(((ShopRecipeGroupData *)s->f4)->entries[1].itemId); break;
        case 2: recipe = ItemRecipe_GetData(((ShopRecipeGroupData *)s->f4)->entries[2].itemId); break;
        case 3: recipe = ItemRecipe_GetData(((ShopRecipeGroupData *)s->f4)->entries[3].itemId); break;
        case 4: recipe = ItemRecipe_GetData(((ShopRecipeGroupData *)s->f4)->entries[4].itemId); break;
        case 5: recipe = ItemRecipe_GetData(((ShopRecipeGroupData *)s->f4)->entries[5].itemId); break;
        case 6: recipe = ItemRecipe_GetData(((ShopRecipeGroupData *)s->f4)->entries[6].itemId); break;
        case 7: recipe = ItemRecipe_GetData(((ShopRecipeGroupData *)s->f4)->entries[7].itemId); break;
        case 8: recipe = ItemRecipe_GetData(((ShopRecipeGroupData *)s->f4)->entries[8].itemId); break;
        case 9: recipe = ItemRecipe_GetData(((ShopRecipeGroupData *)s->f4)->entries[9].itemId); break;
        }
        ItemSelect_SetItemSelectable(itemSelector, recipe->ingredientIds[0], 1);
        ItemSelect_SetItemSelectable(itemSelector, recipe->ingredientIds[1], 1);
        ItemSelect_SetItemSelectable(itemSelector, recipe->ingredientIds[2], 1);
    }
n2:
    j++;
c2:
    if (j < 10) goto b2;
}

#undef G
#pragma pop

extern s32 gShopMainMessageWindowId;
extern u32 SaveData_GetFlag(u32 flagIndex);
extern void SaveData_SetFlag(u32 flagIndex, u32 flagValue);
extern void EventScript_ReleaseChoiceFaceTexture(void);
extern void EventScript_StartQueuedModeScript(u32 mode);
extern u32 EventScript_IsQueueActive(void);
extern void EventScript_EnsureChoiceFaceTexture(u32 faceTextureId, u32 flipX);
extern u32 UiResource_AreLoadsComplete(void);

void Shop_RunRecipeMenuExitSequence(ShopRecipeMenuTaskContext *task)
{
    if (SaveData_GetFlag(0x30) != 0) {
        return;
    }
    SaveData_SetFlag(0x30, 1);
    Obj_RequestCloseById(gShopMainMessageWindowId);
    for (;;) {
        if (Obj_GetStateById(gShopMainMessageWindowId) == 6) {
            gShopMainMessageWindowId = -1;
            break;
        }
        task->cb(1);
    }
    EventScript_ReleaseChoiceFaceTexture();
    EventScript_StartQueuedModeScript(6);
w1:
    if (EventScript_IsQueueActive() != 0) {
        task->cb(1);
        goto w1;
    }
    EventScript_EnsureChoiceFaceTexture(Unit_GetFaceTextureId(Unit_ResolveSelector(0x1a)), 1);
    for (;;) {
        if (UiResource_AreLoadsComplete() != 0) {
            return;
        }
        task->cb(1);
    }
}
