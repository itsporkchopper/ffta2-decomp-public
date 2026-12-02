#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern u32 Unit_GetProperty(Unit *unit, u32 propertyId);
static inline BOOL z(Unit *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL has(Unit *unit, u32 flagMask) {
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}
void Unit_AppendIndexToSavedByteList(Unit *unit) {
    s32 i;
    s32 freeEntryIndex;
    u8 *savedByteList;
    savedByteList = SaveData_GetSecondaryBlockThunk()->savedUnitIndexBytes;
    freeEntryIndex = -1;
    if (z(unit)) return;
    if (has(unit, 0x100)) return;
    unit->flags |= 0x100;
    i = 0;
    goto cond;
body:
    if (savedByteList[i] == 0) {
        freeEntryIndex = i;
        goto done;
    }
    i++;
cond:
    if (i < 8) goto body;
done:
    if (freeEntryIndex < 0) return;
    savedByteList[freeEntryIndex] = Unit_GetProperty(unit, 2) + 1;
}
