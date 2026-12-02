#include "menu_graphics_unit_strip_storage.h"
#include "unit.h"
extern void Battle_CopyCachedUnitOrder(u32 *unitsOut, u32 startIndex, u32 unitCount);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
static inline s32 f1(u32 unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0; }
void MenuGraphics_RefreshUnitStripFlagBits(void)
{
    u32 cachedOrderUnit;
    u8 orderIndex;
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode != 0) return;
    orderIndex = 0;
    goto cond;
body:
    Battle_CopyCachedUnitOrder(&cachedOrderUnit, orderIndex, 1);
    if (f1(cachedOrderUnit)) {
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.marker.markerFlags[orderIndex].alternateMarkerSprites = 1;
    } else {
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.marker.markerFlags[orderIndex].alternateMarkerSprites = 0;
    }
    orderIndex++;
cond:
    if (orderIndex < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.marker.markerEntryCount) goto body;
}
