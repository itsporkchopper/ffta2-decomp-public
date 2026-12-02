#include "types.h"
typedef struct TemporaryUnitPositionOverrideRecordView { struct TemporaryUnitPositionOverrideRecordView *next; u8 pad[0xc]; u32 originalUnit, replacementUnit; } TemporaryUnitPositionOverrideRecordView;
typedef struct { u8 pad[0xa8]; TemporaryUnitPositionOverrideRecordView *activeRecordHead; } TemporaryUnitPositionOverrideWorkspace;
u32 Battle_FindPositionOverrideOriginalUnit(TemporaryUnitPositionOverrideWorkspace *positionOverrideWorkspace, u32 replacementUnit)
{
    TemporaryUnitPositionOverrideRecordView *overrideRecord = positionOverrideWorkspace->activeRecordHead;
    goto cond;
body:
    if (overrideRecord->replacementUnit == replacementUnit) return overrideRecord->originalUnit;
    overrideRecord = overrideRecord->next;
cond:
    if (overrideRecord != 0) goto body;
    return 0;
}
