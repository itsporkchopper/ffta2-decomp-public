#include "types.h"
typedef struct { u8 pad[0xc]; void (*wait)(s32); } TaskYieldPrefixView;
typedef struct { u16 h0; u8 pad[0xe]; u16 itemId; u8 pad2[0xa]; u8 b1c; u8 pad3[3]; } ItemDropMessageView;
typedef struct { ItemDropMessageView messageRecord; u8 dropRenderer[0xf0]; } ItemDropWorkspace;
extern void Inventory_AdjustQuantity(s32, s32);
extern void DropItemRenderer_Init(void *);
extern s32 DropItemRenderer_IsLoadFinished(void *);
extern s32 DropItemRenderer_SpawnBounceAtTile(void *, s32, s32);
extern s32 DropItemRenderer_HasInstances(void *);
extern void DropItemRenderer_Destroy(void *);
extern void MI_CpuFill8(void *, u32, u32);
extern void BattleVisual_RunMessageAndUnitSummaryList(void *, TaskYieldPrefixView *);
void BattleVisual_RequestItemIncrementAndShowDrop(u16 itemId, s32 tileX, s32 tileY, TaskYieldPrefixView *yieldContext)
{
    ItemDropWorkspace dropWorkspace;
    Inventory_AdjustQuantity(itemId, 1);
    DropItemRenderer_Init(dropWorkspace.dropRenderer);
    goto c1;
b1:
    yieldContext->wait(1);
c1:
    if (DropItemRenderer_IsLoadFinished(dropWorkspace.dropRenderer) == 0) goto b1;
    goto c2;
b2:
    yieldContext->wait(1);
c2:
    if (DropItemRenderer_SpawnBounceAtTile(dropWorkspace.dropRenderer, tileX, tileY) == 0) goto b2;
    goto c3;
b3:
    yieldContext->wait(1);
c3:
    if (DropItemRenderer_HasInstances(dropWorkspace.dropRenderer) != 0) goto b3;
    DropItemRenderer_Destroy(dropWorkspace.dropRenderer);
    MI_CpuFill8(&dropWorkspace.messageRecord, 0, 0x20);
    dropWorkspace.messageRecord.itemId = itemId;
    dropWorkspace.messageRecord.b1c = 0;
    BattleVisual_RunMessageAndUnitSummaryList(&dropWorkspace.messageRecord, yieldContext);
}
