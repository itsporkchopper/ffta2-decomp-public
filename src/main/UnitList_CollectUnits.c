#include "types.h"
extern void MI_CpuFill8(void *, u32, u32);
extern s32 UnitRoster_CollectEligibleEntryAssignedUnits(u32 entryId, u32 *out, s32 max);
extern s32 Battle_CollectUnitsByPredicate(u32 *out, s32 max, BOOL (*pred)(u32));
extern s32 UnitRoster_CollectUnits(u32 *out, s32 max, s32 mode);
extern s32 UnitList_CollectUnitsWithHighestSlotPercentAtLeastFifty(u32 *out, s32 max);
extern s32 UnitList_CollectUnitsInSavedIndexByteList(u32 *out, s32 max);
extern BOOL UnitList_IsKoUnitEligible(u32);
extern BOOL UnitList_IsNonKoUnitEligible(u32);
extern BOOL UnitList_IsItemClassPermissionOverrideUnitEligible(u32);
s32 UnitList_CollectUnits(u32 mode, u32 selectionArgument, u32 *out, s32 max) {
    if (out != 0) MI_CpuFill8(out, 0, max * 4);
    switch (mode) {
    case 0: break;
    case 1: return UnitRoster_CollectEligibleEntryAssignedUnits((u16)selectionArgument, out, max);
    case 2: return Battle_CollectUnitsByPredicate(out, max, UnitList_IsKoUnitEligible);
    case 3: return UnitRoster_CollectUnits(out, max, 0);
    case 4: return UnitList_CollectUnitsWithHighestSlotPercentAtLeastFifty(out, max);
    case 5: return Battle_CollectUnitsByPredicate(out, max, UnitList_IsNonKoUnitEligible);
    case 6: return UnitRoster_CollectUnits(out, max, 1);
    case 7: return UnitRoster_CollectUnits(out, max, 2);
    case 8: return UnitList_CollectUnitsInSavedIndexByteList(out, max);
    case 9: return Battle_CollectUnitsByPredicate(out, max, UnitList_IsItemClassPermissionOverrideUnitEligible);
    }
    return 0;
}
