#include "types.h"
typedef struct TemporaryUnitPositionOverrideRecordView { struct TemporaryUnitPositionOverrideRecordView *next; u8 pad[0xc]; u32 originalUnit, replacementUnit; } TemporaryUnitPositionOverrideRecordView;
typedef struct { u8 pad[0xa8]; TemporaryUnitPositionOverrideRecordView *activeRecordHead; } TemporaryUnitPositionOverrideWorkspace;
u32 Battle_FindPositionOverrideReplacementUnit(TemporaryUnitPositionOverrideWorkspace *positionOverrideWorkspace, u32 originalUnit)
{
    TemporaryUnitPositionOverrideRecordView *overrideRecord = positionOverrideWorkspace->activeRecordHead;
    goto cond;
body:
    if (overrideRecord->originalUnit == originalUnit) return overrideRecord->replacementUnit;
    overrideRecord = overrideRecord->next;
cond:
    if (overrideRecord != 0) goto body;
    return 0;
}
