#include "types.h"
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

typedef struct {
    u8 pad0[4];
    PartyMenuGroupedUnitEntryView *entryStorage;
    PartyMenuGroupedUnitEntryView *entryPointers[0x19];
    PartyMenuGroupedUnitEntryView *selectedEntry;
    PartyMenuGroupedUnitEntryView *initialSelectedEntry;
    PartyMenuGroupedUnitEntryView *extraEntry;
    u8 pad78[0x607 - 0x78];
    s8 entryRecordCount;
    s8 entryCount;
    s8 selectedEntryIndex;
    u8 pad60a[0x620 - 0x60a];
    u32 pad_0 : 4;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} PartyMenuGroupedUnitContextView;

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

void PartyMenu_BuildGroupedUnitEntries(PartyMenuGroupedUnitContextView *context) {
    struct { u32 sortWorkspace[25]; struct { u32 A[12]; u32 B[12]; u32 C[12]; } groupedUnits; u32 unitList[24]; } work;
    u32 initialSelectedUnit;
    s32 orderedUnitCount, unitIndex, a, c, b;
    s32 flag;
    PartyMenuGroupedUnitEntryView *entryCursor;

    initialSelectedUnit = PartyMenu_GetInitialSelectedUnit();
    context->f4 = 1;
    context->f5 = 1;
    context->f6 = 1;
    context->entryRecordCount = UnitList_CollectUnits(5, 0, work.unitList, 0x18);
    context->entryCount = context->entryRecordCount;
    context->entryStorage = alloc(0x70 * context->entryRecordCount);
    MI_CpuFill8(context->entryStorage, 0, (s8)context->entryRecordCount * 0x70);
    MI_CpuFill8(&work.groupedUnits, 0, 0x90);
    unitIndex = b = c = a = 0;
    goto cond;
body:
    {
        u32 candidateUnit = work.unitList[unitIndex];
        s32 x = 0;
        s32 y = 0;
        if (chk(candidateUnit, 8, 1) ? 1 : y) {
        } else if (!chk(candidateUnit, 8, 4)) {
            y = 1;
        }
        if (y) {
            if (!chk(candidateUnit, 8, 0x20)) {
                x = 1;
            }
        }
        if (x) {
            work.groupedUnits.A[a] = work.unitList[unitIndex];
            a++;
        } else if (chk(work.unitList[unitIndex], 8, 1)) {
            work.groupedUnits.B[b] = work.unitList[unitIndex];
            b++;
        } else if (chk(work.unitList[unitIndex], 8, 4)) {
            work.groupedUnits.C[c] = work.unitList[unitIndex];
            c++;
        }
    }
    unitIndex++;
cond:
    if (unitIndex < context->entryRecordCount) goto body;
    if (a > 1) Array_SortRecordsWithWorkspace(work.sortWorkspace, work.groupedUnits.A, 4, a, UnitSort_CompareAssignedNumbers);
    if (b > 1) Array_SortRecordsWithWorkspace(work.sortWorkspace, work.groupedUnits.B, 4, b, UnitSort_CompareAssignedNumbers);
    if (c > 1) Array_SortRecordsWithWorkspace(work.sortWorkspace, work.groupedUnits.C, 4, c, UnitSort_CompareAssignedNumbers);
    MI_CpuFill8(work.unitList, 0, 0x60);
    orderedUnitCount = 0;
    flag = chk(initialSelectedUnit, 8, 1);
    if (flag) {
        unitIndex = 0;
        FIRSTCOPY(l1, work.groupedUnits.B, b)
        COPY(l2, work.groupedUnits.A, a)
        COPY(l3, work.groupedUnits.C, c)
    } else if (chk(initialSelectedUnit, 8, 4)) {
        unitIndex = 0;
        FIRSTCOPY(l4, work.groupedUnits.C, c)
        COPY(l5, work.groupedUnits.A, a)
        COPY(l6, work.groupedUnits.B, b)
    } else {
        unitIndex = 0;
        FIRSTCOPY(l7, work.groupedUnits.A, a)
        COPY(l8, work.groupedUnits.C, c)
        COPY(l9, work.groupedUnits.B, b)
    }
    entryCursor = context->entryStorage;
    unitIndex = 0;
    goto final_cond;
final_body:
    {
        context->entryPointers[unitIndex] = entryCursor;
        entryCursor->unit = work.unitList[unitIndex];
        entryCursor->tileX = Unit_GetBattleSlotProperty(entryCursor->unit, 0x2e);
        entryCursor->tileY = Unit_GetBattleSlotProperty(entryCursor->unit, 0x2f);
        if (initialSelectedUnit == work.unitList[unitIndex]) {
            context->initialSelectedEntry = entryCursor;
            context->selectedEntry = entryCursor;
            context->selectedEntryIndex = unitIndex;
        }
    }
    unitIndex++;
    entryCursor++;
final_cond:
    if (unitIndex < context->entryRecordCount) goto final_body;
    *(PartyMenuGroupedUnitEntryView * volatile *)&context->extraEntry = 0;
}
