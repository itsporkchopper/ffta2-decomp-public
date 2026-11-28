#include "types.h"
typedef struct { u8 pad[0x6d6]; u8 stripDisplayMode; u8 stripEntryCount; } MenuGraphicsStripFlagRefreshStateView;
typedef struct { u8 alternateMarkerSprites : 1; } MenuGraphicsCachedOrderUnitFlagByteView;
extern MenuGraphicsStripFlagRefreshStateView gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern MenuGraphicsCachedOrderUnitFlagByteView gMenuGraphicsUnitStripFlagOneStorage[];
extern void Battle_CopyCachedUnitOrder(u32 *unitsOut, u32 startIndex, u32 unitCount);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
static inline s32 f1(u32 unit) { return (Unit_GetProperty(unit, 8) & 1) != 0; }
void MenuGraphics_RefreshUnitStripFlagBits(void)
{
    u32 cachedOrderUnit;
    u8 orderIndex;
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode != 0) return;
    orderIndex = 0;
    goto cond;
body:
    Battle_CopyCachedUnitOrder(&cachedOrderUnit, orderIndex, 1);
    if (f1(cachedOrderUnit)) {
        gMenuGraphicsUnitStripFlagOneStorage[orderIndex].alternateMarkerSprites = 1;
    } else {
        gMenuGraphicsUnitStripFlagOneStorage[orderIndex].alternateMarkerSprites = 0;
    }
    orderIndex++;
cond:
    if (orderIndex < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripEntryCount) goto body;
}
