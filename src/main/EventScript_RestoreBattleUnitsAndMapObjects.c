#include "unit.h"
#include "battle_slot.h"
#include "battle_context.h"

#include "save_data.h"
extern BattleSlot *BattleSlot_GetArray(void);
extern void *BattleSlot_GetProperty(void *, s32);
extern u8 *UnitRoster_GetArray(void);
extern u8 *Unit_GetAuxiliaryFullRecordPool(void);
extern u8 *Unit_GetCompactRecordPool(void);
extern u32 Unit_EncodeStorageReference(void *);
extern void BattleSlot_UpdateDerivedProperties(void *);
extern void Battle_InsertUnitPointer(void *);
extern u32 Unit_GetProperty(void *, s32);
extern s32 Unit_TestFlagSafe(void *, s32);
extern BattleContext *Battle_GetContext(void);
extern void UnitActor_GetOrCreateDefault(u8 *, void *);
extern void EventScript_SetUnitTilePositionAndSyncActor(void *, s32, s32);
extern void UnitActor_SetAlphaByUnit(void *, s32);
extern void UnitActor_SetAlphaFactorByUnit(void *, s32);
extern void UnitActor_LockAlphaFactorByUnit(void *);
extern SaveMapObjectTileData *BattleMapObject_GetActiveTileDataByIndex(s32);
extern void BattleMapObject_CreateForTileData(u8 *, SaveMapObjectTileData *);
extern void Map_ApplySavedTileHighBitState(void);

static inline BOOL t20(void *unit) { return (Unit_GetProperty(unit, 8) & 0x20) != 0; }
static inline BOOL t80(void *unit) { return (Unit_GetProperty(unit, 8) & 0x80) != 0; }

#pragma opt_lifetimes off
void EventScript_RestoreBattleUnitsAndMapObjects(void)
{
    BattleSlot *battleSlot = BattleSlot_GetArray();
    u8 *unit;
    u32 storageReference;
    u32 skipDefaultActorCreation;
    u32 actorAlphaFlags;
    s32 recordIndex;

    recordIndex = 0;
    goto cond;
body:
    storageReference = (u16)((u32)BattleSlot_GetProperty(battleSlot, 0x38) >> 16);
    if (storageReference == 0) goto next;
    switch (storageReference >> 8) {
    case 0:
        unit = UnitRoster_GetArray() + ((storageReference & 0xff) - 1) * 0x11c;
        break;
    case 1:
        unit = Unit_GetAuxiliaryFullRecordPool() + ((storageReference & 0xff) - 1) * 0x11c;
        break;
    case 4:
        unit = Unit_GetCompactRecordPool() + ((storageReference & 0xff) - 1) * 0x14;
        break;
    }
    ((Unit *)unit)->battleSlot = battleSlot;
    battleSlot->unit = (Unit *)unit;
    battleSlot->flags = (u16)battleSlot->flags;
    battleSlot->flags |= Unit_EncodeStorageReference(unit);
    BattleSlot_UpdateDerivedProperties(battleSlot);
    Battle_InsertUnitPointer(unit);
    skipDefaultActorCreation = 0;
    if (t20(unit)) {
        if (t80(unit)) {
            skipDefaultActorCreation = 1;
        }
    }
    if (skipDefaultActorCreation != 0) goto next;
    if (Unit_TestFlagSafe(unit, 1) != 0) goto next;
    UnitActor_GetOrCreateDefault((u8 *)&Battle_GetContext()->actorManager, unit);
    EventScript_SetUnitTilePositionAndSyncActor(unit, battleSlot->tileX, battleSlot->tileY);
    actorAlphaFlags = (u32)BattleSlot_GetProperty(battleSlot, 0x3a);
    if (actorAlphaFlags & 1) UnitActor_SetAlphaByUnit(unit, 0);
    if (actorAlphaFlags & 2) UnitActor_SetAlphaFactorByUnit(unit, 0);
    if (actorAlphaFlags & 4) UnitActor_LockAlphaFactorByUnit(unit);
next:
    recordIndex++;
    battleSlot++;
cond:
    if (recordIndex < 0x12) goto body;
    recordIndex = 0;
    goto cond2;
body2:
    {
        SaveMapObjectTileData *tileData = BattleMapObject_GetActiveTileDataByIndex(recordIndex);
        if (tileData != 0) {
            tileData->auxPlaybackOverride = tileData->auxPlaybackOverrideSnapshot;
            BattleMapObject_CreateForTileData(Battle_GetContext()->mapObjectManager, tileData);
        }
    }
    recordIndex++;
cond2:
    if (recordIndex < 0x18) goto body2;
    Map_ApplySavedTileHighBitState();
}
