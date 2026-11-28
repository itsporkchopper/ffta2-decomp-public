#include "types.h"

typedef struct {
    u32 f0;
    u16 f4;
    u8 b6;
    u8 b7;
    u8 b8;
    u8 b9;
    u8 b10;
    u8 b11;
} T;


typedef struct {
    u32 abilityNameAddress;
    u16 abilityId;
    u16 pad;
    u32 progressLimit : 8;
    u32 mid : 10;
    u32 b18 : 1;
} ItemAbilityPreviewDisplayRowView;

typedef struct {
    u8 labelTextureData[0x200];
    u8 paletteIndex : 8;
    u8 pad1[3];
    u32 textureUploadPending : 1;
} ItemAbilityPreviewLabelTextureView;

typedef struct {
    u8 pad[0x80];
    u8 itemIconPaletteIndex : 8;
    u8 pad1[7];
    ItemAbilityPreviewLabelTextureView labelTextures[3];
    u8 pad2[0x6a0 - 0x88 - 3 * 0x208];
    T t[16];
} A;

typedef struct ItemAbilityPreviewListPrefixView ItemAbilityPreviewListPrefixView;
struct ItemAbilityPreviewListPrefixView {
    u8 pad[0x7c - 0];
    u8 *contentObject;
    u8 pad0[0x9e - 0x80];
    s16 columnCount;
    u8 pad1[0xc4 - 0xa0];
    u32 flags;
};


typedef struct {
    u8 pad[0x7c];
    void *f7c;
    A *f80;
    u32 f84;
} Y;

typedef struct {
    s16 f1c;
    u16 pad;
} Z;

typedef struct {
    u8 pad0[0x1c];
    s16 xPosition;
    u16 pad1;
    u16 width;
    u16 height;
    u8 elementStorage[0x7c - 0x24];
    ItemAbilityPreviewListPrefixView *abilityList;
    A *previewStorage;
    u32 itemIconTexture;
    u8 f88[0x8c - 0x88];
    u8 hitRects[0x1d0 - 0x8c];
    u16 itemId;
    u8 pad2[6 - 2];
    s8 helpWaitState;
} ItemAbilityPreviewPanelPrefixView;

extern void *Mem_AllocFromHeap();
extern void MI_CpuFill8();
extern u32 Msg_GetString();
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex();
extern s32 ItemAbility_BuildLearningRows();
extern void JobLabel_CopyTexture();
extern void UiList_ConfigureGrid();
extern void UiElements_SetTextBufferSlotBlockCount();
extern void UiElements_RebuildTextBuffers();
extern s32 UiTextPanel_GetStateById();
extern void UiTextPanel_Show();
extern u8 *UiElement_FindById();
extern void UiImage_SetTexture();
extern void UiImage_QueueTextureUpload();
extern void UiImage_SetPaletteIndex();
extern void UiText_SetString();
extern s32 UiTextPanel_GetMinimumGroupY();
extern void UiObj_SetRect();
extern void UiList_InitHitRects();

#pragma opt_strength_reduction off
#pragma opt_common_subs off
void ItemMenu_RebuildAbilityPreview(ItemAbilityPreviewPanelPrefixView *previewPanel)
{
    A *previewStorage;
    T *itemHeaderRow;
    ItemAbilityPreviewDisplayRowView *d;
    ItemAbilityPreviewLabelTextureView *labelTexture;
    s32 i;
    s32 n;
    s32 learningRowByteOffset;

    previewPanel->previewStorage = Mem_AllocFromHeap(5, 0x6f4, 2, 0);
    MI_CpuFill8(previewPanel->previewStorage, 0, 0x6f4);
    previewStorage = previewPanel->previewStorage;
    itemHeaderRow = previewStorage->t;
    itemHeaderRow->f4 = previewPanel->itemId;
    itemHeaderRow->f0 = Msg_GetString((u16)(itemHeaderRow->f4 + 0x2af8), 0, 0);
    previewStorage->itemIconPaletteIndex = ItemIcon_CopyTextureAndGetPaletteIndex(previewStorage, itemHeaderRow->f4);
    n = ItemAbility_BuildLearningRows(0, itemHeaderRow->f4, 3, &previewStorage->t[4]);
    d = (ItemAbilityPreviewDisplayRowView *)&previewStorage->t[1];
    i = 0;
    goto cond;
body:
    {
        learningRowByteOffset = i * 12;
        d->abilityId = *(u16 *)((u8 *)previewStorage + learningRowByteOffset + 0x6d4);
        d->abilityNameAddress = Msg_GetString((u16)(d->abilityId + 0x3b8 + 0x800), 0, 0);
        d->progressLimit = *((u8 *)previewStorage + learningRowByteOffset + 0x6da);
        labelTexture = &previewStorage->labelTextures[i];
        labelTexture->textureUploadPending = 1;
        labelTexture->paletteIndex = 0;
        MI_CpuFill8(labelTexture, 0, 0x200);
        if (*((u8 *)previewStorage + learningRowByteOffset + 0x6d7) == 0) {
            d->b18 = 1;
            JobLabel_CopyTexture(labelTexture, *((u8 *)previewStorage + learningRowByteOffset + 0x6d9));
        }
        i++;
        d++;
    }
cond:
    if (i < n) goto body;
    UiList_ConfigureGrid(previewPanel->abilityList, previewPanel->abilityList->columnCount, (s16)n, 0);
    n = (s32)(previewPanel->abilityList ? previewPanel->abilityList->contentObject : 0);
    if (n != 0) UiElements_SetTextBufferSlotBlockCount((u8 *)n + 0x24, 0x18);
    n = (s32)(previewPanel->abilityList ? previewPanel->abilityList->contentObject : 0);
    if (n != 0) UiElements_RebuildTextBuffers((u8 *)n + 0x24);
    if (UiTextPanel_GetStateById(0x48) != 4) {
        UiTextPanel_Show(0, 0x48, 0x233b, 0);
    }
    d = (ItemAbilityPreviewDisplayRowView *)UiElement_FindById(previewPanel->elementStorage, 0x13);
    UiImage_SetTexture(d, previewPanel->itemIconTexture);
    UiImage_QueueTextureUpload(d, 0, previewStorage, 0x80);
    UiImage_SetPaletteIndex(d, previewStorage->itemIconPaletteIndex);
    d = (ItemAbilityPreviewDisplayRowView *)UiElement_FindById(previewPanel->elementStorage, 0x14);
    UiText_SetString(d, previewStorage->t[0].f0, 0);
    i = previewPanel->height;
    UiObj_SetRect(previewPanel, previewPanel->xPosition, (s16)(UiTextPanel_GetMinimumGroupY(0) - i - 1), previewPanel->width, i);
    UiList_InitHitRects(previewPanel->abilityList, previewPanel->hitRects, 0xffff, 0);
    if (previewPanel->abilityList != 0) previewPanel->abilityList->flags |= 0x400;
    if (previewPanel->abilityList != 0) previewPanel->abilityList->flags &= ~0x20;
    previewPanel->helpWaitState = 6;
}
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
