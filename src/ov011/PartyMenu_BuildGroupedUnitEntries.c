#include "party_menu.h"
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_common_subs off
#pragma opt_lifetimes off

typedef struct {
    u32 unit;
    u8 pad4[0x6a];
    u8 tileX;
    u8 tileY;
} PartyMenuGroupedUnitEntryView;

extern u32 PartyMenu_GetInitialSelectedUnit(void);
extern u32 UnitList_CollectUnits(u32, u32, u32 *, u32);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern u32 Unit_GetProperty(u32, s32);
extern u8 Unit_GetBattleSlotProperty(u32, s32);
extern void Array_SortRecordsWithWorkspace(void *, void *, s32, s32, s32 (*)(void *, void *));
extern s32 UnitSort_CompareAssignedNumbers(void *, void *);

static inline void *alloc(s32 signedSizeBytes) {
    s32 allocateFromFront;
    s32 allocationSizeBytes = signedSizeBytes;
    allocateFromFront = signedSizeBytes < 0 ? 0 : (allocationSizeBytes = signedSizeBytes, 1);
    if (allocationSizeBytes < 0) {
        allocationSizeBytes = -allocationSizeBytes;
    }
    return Mem_AllocFromHeap(5, allocationSizeBytes, 2, allocateFromFront);
}

static inline BOOL chk(u32 unit, s32 propertyId, u32 propertyMask) {
    return (Unit_GetProperty(unit, propertyId) & propertyMask) != 0;
}

#define FIRSTCOPY(L, src, n) \
    goto L##c; \
    L##b: \
    work.unitList[orderedUnitCount] = src[unitIndex]; unitIndex++; orderedUnitCount++; \
    L##c: \
    if (unitIndex < n) goto L##b;

#define COPY(L, src, n) \
    unitIndex = 0; \
    goto L##c; \
    L##b: \
    work.unitList[orderedUnitCount] = src[unitIndex]; unitIndex++; orderedUnitCount++; \
    L##c: \
    if (unitIndex < n) goto L##b;

void PartyMenu_BuildGroupedUnitEntries(PartyMenuContext *context) {
    struct { u32 sortWorkspace[25]; struct { u32 flags0x1And0x4And0x20ClearUnits[12]; u32 enemySideUnits[12]; u32 flag0x4Units[12]; } groupedUnits; u32 unitList[24]; } work;
    u32 initialSelectedUnit;
    s32 orderedUnitCount, unitIndex, flags0x1And0x4And0x20ClearCount, flag0x4Count, enemySideCount;
    s32 initialUnitIsEnemySide;
    PartyMenuGroupedUnitEntryView *entryCursor;

    initialSelectedUnit = PartyMenu_GetInitialSelectedUnit();
    context->flags.unitSelectCancelEnabled = 1;
    context->flags.unitCommandsCloseEnabled = 1;
    context->flags.unitCycleEnabled = 1;
    context->entryRecordCount = UnitList_CollectUnits(5, 0, work.unitList, 0x18);
    context->entryCount = context->entryRecordCount;
    context->entryStorage = alloc(0x70 * context->entryRecordCount);
    MI_CpuFill8(context->entryStorage, 0, (s8)context->entryRecordCount * 0x70);
    MI_CpuFill8(&work.groupedUnits, 0, 0x90);
    unitIndex = enemySideCount = flag0x4Count = flags0x1And0x4And0x20ClearCount = 0;
    goto cond;
body:
    {
        u32 candidateUnit = work.unitList[unitIndex];
        s32 unitFlagsBits0And2And5Clear = 0;
        s32 unitFlagsBits0And2Clear = 0;
        if (chk(candidateUnit, 8, 1) ? 1 : unitFlagsBits0And2Clear) {
        } else if (!chk(candidateUnit, 8, 4)) {
            unitFlagsBits0And2Clear = 1;
        }
        if (unitFlagsBits0And2Clear) {
            if (!chk(candidateUnit, 8, 0x20)) {
                unitFlagsBits0And2And5Clear = 1;
            }
        }
        if (unitFlagsBits0And2And5Clear) {
            work.groupedUnits.flags0x1And0x4And0x20ClearUnits[flags0x1And0x4And0x20ClearCount] = work.unitList[unitIndex];
            flags0x1And0x4And0x20ClearCount++;
        } else if (chk(work.unitList[unitIndex], 8, 1)) {
            work.groupedUnits.enemySideUnits[enemySideCount] = work.unitList[unitIndex];
            enemySideCount++;
        } else if (chk(work.unitList[unitIndex], 8, 4)) {
            work.groupedUnits.flag0x4Units[flag0x4Count] = work.unitList[unitIndex];
            flag0x4Count++;
        }
    }
    unitIndex++;
cond:
    if (unitIndex < context->entryRecordCount) goto body;
    if (flags0x1And0x4And0x20ClearCount > 1) Array_SortRecordsWithWorkspace(work.sortWorkspace, work.groupedUnits.flags0x1And0x4And0x20ClearUnits, 4, flags0x1And0x4And0x20ClearCount, UnitSort_CompareAssignedNumbers);
    if (enemySideCount > 1) Array_SortRecordsWithWorkspace(work.sortWorkspace, work.groupedUnits.enemySideUnits, 4, enemySideCount, UnitSort_CompareAssignedNumbers);
    if (flag0x4Count > 1) Array_SortRecordsWithWorkspace(work.sortWorkspace, work.groupedUnits.flag0x4Units, 4, flag0x4Count, UnitSort_CompareAssignedNumbers);
    MI_CpuFill8(work.unitList, 0, 0x60);
    orderedUnitCount = 0;
    initialUnitIsEnemySide = chk(initialSelectedUnit, 8, 1);
    if (initialUnitIsEnemySide) {
        unitIndex = 0;
        FIRSTCOPY(l1, work.groupedUnits.enemySideUnits, enemySideCount)
        COPY(l2, work.groupedUnits.flags0x1And0x4And0x20ClearUnits, flags0x1And0x4And0x20ClearCount)
        COPY(l3, work.groupedUnits.flag0x4Units, flag0x4Count)
    } else if (chk(initialSelectedUnit, 8, 4)) {
        unitIndex = 0;
        FIRSTCOPY(l4, work.groupedUnits.flag0x4Units, flag0x4Count)
        COPY(l5, work.groupedUnits.flags0x1And0x4And0x20ClearUnits, flags0x1And0x4And0x20ClearCount)
        COPY(l6, work.groupedUnits.enemySideUnits, enemySideCount)
    } else {
        unitIndex = 0;
        FIRSTCOPY(l7, work.groupedUnits.flags0x1And0x4And0x20ClearUnits, flags0x1And0x4And0x20ClearCount)
        COPY(l8, work.groupedUnits.flag0x4Units, flag0x4Count)
        COPY(l9, work.groupedUnits.enemySideUnits, enemySideCount)
    }
    entryCursor = (PartyMenuGroupedUnitEntryView *)context->entryStorage;
    unitIndex = 0;
    goto final_cond;
final_body:
    {
        context->entries[unitIndex] = (struct PartyMenuUnitEntry *)entryCursor;
        entryCursor->unit = work.unitList[unitIndex];
        entryCursor->tileX = Unit_GetBattleSlotProperty(entryCursor->unit, 0x2e);
        entryCursor->tileY = Unit_GetBattleSlotProperty(entryCursor->unit, 0x2f);
        if (initialSelectedUnit == work.unitList[unitIndex]) {
            context->initialSelectedEntry = (struct PartyMenuUnitEntry *)entryCursor;
            context->selectedEntry = (struct PartyMenuUnitEntry *)entryCursor;
            context->selectedEntryIndex = unitIndex;
        }
    }
    unitIndex++;
    entryCursor++;
final_cond:
    if (unitIndex < context->entryRecordCount) goto final_body;
    *(struct PartyMenuUnitEntry * volatile *)&context->extraEntry = 0;
}
