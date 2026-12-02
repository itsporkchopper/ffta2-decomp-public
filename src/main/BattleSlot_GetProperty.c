#include "battle_slot.h"

u32 BattleSlot_GetProperty(BattleSlot *battleSlot, s32 id)
{
    if (battleSlot == 0) {
        return 0;
    }
    if (id < 0x2b) {
        id = 0x2b;
    } else if (id > 0x4a) {
        id = 0x4a;
    }
    switch (id - 0x2c) {
    case 0: return battleSlot->unk_04;
    case 1: return battleSlot->unk_06;
    case 2: return battleSlot->tileX;
    case 3: return battleSlot->tileY;
    case 4: return battleSlot->facingDirection;
    case 5: return battleSlot->turnStartCount;
    case 6: return battleSlot->readiness;
    case 7: return battleSlot->derivedReadinessIncrement;
    case 8: return battleSlot->derivedMovementCostLimit;
    case 9: return battleSlot->slotPercent;
    case 10: return battleSlot->replacementChance;
    case 11: return battleSlot->replacementStockRecordId;
    case 12: return battleSlot->flags;
    case 13: return battleSlot->aiProgramIndex;
    case 14: return battleSlot->visibilityFlags;
    case 15: return battleSlot->entryGrowthBonusBase;
    case 16: return battleSlot->summaryRow4Flag;
    case 17: return battleSlot->summaryItemRowsFlag;
    case 18: return battleSlot->summaryRow5Flag;
    case 19: return battleSlot->eventTemplateIndexPlusOne;
    case 25: return (u32)&battleSlot->derivedMovementMode;
    case 26: return battleSlot->derivedStepHeightLimit;
    case 27: return battleSlot->derivedStepHeightLimitPlusOne;
    case 28: return battleSlot->derivedMovementMode;
    case 29: return battleSlot->derivedProperty49;
    case 30: return (u32)battleSlot->unit;
    case 20: return (u32)battleSlot->statusCounters;
    case 21: return (u32)battleSlot->recordedOutcomeBytes;
    case 22: return battleSlot->firstRelationPartner;
    case 23: return battleSlot->secondRelationPartner;
    case 24: return battleSlot->reciprocalFlagRelationPartner;
    }
    return 0;
}
