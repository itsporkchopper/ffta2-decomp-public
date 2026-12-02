#include "battle_slot.h"
typedef struct TemporaryUnitPositionOverrideRecordView { struct TemporaryUnitPositionOverrideRecordView *next; u8 pad[0xc]; u32 originalUnit, replacementUnit; u8 savedOriginalTileX, savedOriginalTileY, savedReplacementTileX, savedReplacementTileY; } TemporaryUnitPositionOverrideRecordView;
typedef struct { u8 pad[0xa8]; TemporaryUnitPositionOverrideRecordView *activeRecordHead; } TemporaryUnitPositionOverrideWorkspace;
extern BattleSlot *Unit_GetProperty(u32, u32);
void Battle_ApplySwappedSavedUnitPositions(TemporaryUnitPositionOverrideWorkspace *positionOverrideWorkspace)
{
    TemporaryUnitPositionOverrideRecordView *overrideRecord = positionOverrideWorkspace->activeRecordHead;
    BattleSlot *battleSlot;
    goto cond;
body:
    battleSlot = Unit_GetProperty(overrideRecord->replacementUnit, 1);
    battleSlot->tileX = overrideRecord->savedOriginalTileX;
    battleSlot->tileY = overrideRecord->savedOriginalTileY;
    battleSlot = Unit_GetProperty(overrideRecord->originalUnit, 1);
    battleSlot->tileX = overrideRecord->savedReplacementTileX;
    battleSlot->tileY = overrideRecord->savedReplacementTileY;
    overrideRecord = overrideRecord->next;
cond:
    if (overrideRecord != 0) goto body;
}
