#include "save_data.h"
typedef struct { u32 nextEntry; } BattleMapObjectListLink;
typedef struct {
    u8 unk_000[0x1e0];
    BattleMapObjectListLink *entryListHead;
} BattleMapObjectListContextView;
struct BattleMapObjectUnlinkContextView;
struct BattleMapObjectUnlinkEntryView;
extern SaveMapObjectTileData *BattleMapObject_UnlinkEntry(
    struct BattleMapObjectUnlinkContextView *context, struct BattleMapObjectUnlinkEntryView *entry);
extern void BattleMapObject_TryClearTileData(void *tileData);
extern void MI_CpuFill8(void *, u32, u32);
void BattleMapObject_ClearAllEntries(BattleMapObjectListContextView *mapObjectContext)
{
    BattleMapObjectListLink *mapObjectEntry = mapObjectContext->entryListHead;
    BattleMapObjectListLink *nextEntry;
    SaveMapObjectTileData *tileData;
    goto cond;
body:
    nextEntry = (BattleMapObjectListLink *)mapObjectEntry->nextEntry;
    tileData = BattleMapObject_UnlinkEntry((struct BattleMapObjectUnlinkContextView *)mapObjectContext,
                                          (struct BattleMapObjectUnlinkEntryView *)mapObjectEntry);
    BattleMapObject_TryClearTileData(tileData);
    mapObjectEntry = nextEntry;
cond:
    if (mapObjectEntry != 0) goto body;
    MI_CpuFill8(mapObjectContext, 0, 0x1e4);
}
