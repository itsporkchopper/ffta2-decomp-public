#include "save_data.h"
typedef struct BattleMapObjectUnlinkEntryView {
    u32 unk_00;
    u32 unk_04;
    u32 useCount;
    u32 tileData;
    u32 unk_10;
} BattleMapObjectUnlinkEntryView;
typedef struct BattleMapObjectUnlinkContextView {
    u8 unk_000[0x1e0];
    void *entryListHead;
} BattleMapObjectUnlinkContextView;
extern void *List_Remove(void *, BattleMapObjectUnlinkEntryView *);
extern void BattleMapObject_SetAuxPlaybackEnabled(BattleMapObjectUnlinkEntryView *, u32, u32);
extern SaveMapObjectTileData *BattleMapObject_GetTileData(BattleMapObjectUnlinkEntryView *);
SaveMapObjectTileData *BattleMapObject_UnlinkEntry(BattleMapObjectUnlinkContextView *mapObjectContext, BattleMapObjectUnlinkEntryView *mapObjectEntry)
{
    mapObjectEntry->useCount = mapObjectEntry->useCount - 1;
    mapObjectContext->entryListHead = List_Remove(mapObjectContext->entryListHead, mapObjectEntry);
    BattleMapObject_SetAuxPlaybackEnabled(mapObjectEntry, 0, 0);
    return BattleMapObject_GetTileData(mapObjectEntry);
}
