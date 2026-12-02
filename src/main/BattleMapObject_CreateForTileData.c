#include "types.h"
typedef struct { u32 a : 4; u32 b : 4; u32 c : 4; u32 d : 4; u32 e : 1; u32 f : 1; u32 g : 1; u32 h : 3; } W;
typedef struct { u32 f0, f4, useCount, tileData, f10; } E;
typedef struct { u8 p[0x1e0]; void *entryListHead; } O;
extern E *BattleMapObject_FindUnusedEntrySlot(void *);
extern void MI_CpuFill8(void *, u32, u32);
extern u32 BattleMapObject_IsTileAuxPlaybackAllowed(u32);
extern void BattleMapObject_SetAuxPlaybackEnabled(E *, u32, u32);
extern void *List_Prepend(void *, E *);
E *BattleMapObject_CreateForTileData(O *mapObjectContext, u32 tileData)
{
    E *mapObjectEntry = BattleMapObject_FindUnusedEntrySlot(mapObjectContext);
    if (mapObjectEntry == 0) return 0;
    MI_CpuFill8(mapObjectEntry, 0, 0x14);
    mapObjectEntry->tileData = tileData;
    mapObjectEntry->useCount++;
    BattleMapObject_SetAuxPlaybackEnabled(mapObjectEntry, BattleMapObject_IsTileAuxPlaybackAllowed(tileData), 0);
    mapObjectContext->entryListHead = List_Prepend(mapObjectContext->entryListHead, mapObjectEntry);
    return mapObjectEntry;
}
