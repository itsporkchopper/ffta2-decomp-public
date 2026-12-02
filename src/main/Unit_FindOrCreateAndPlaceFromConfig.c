#include "unit.h"
extern u32 Unit_GetProperty(u32, u32);
extern u32 UnitRoster_GetArray();
extern u32 Unit_FindByTemplate();
extern u32 Unit_FindFreeRecord();
extern void MI_CpuFill8();
extern void Unit_InitRecord();
extern void Unit_RerollDuplicateName();
extern u32 UnitData_GetProperty();
extern void Unit_PlaceInBattle();
typedef struct { u8 templateId, unitType; u8 p[12]; u16 unitFlags; u32 rest[3]; } UnitPlacementCreationConfigView;
typedef struct { u32 words[7]; } UnitPlacementConfigCopyWords;
typedef struct { UnitPlacementCreationConfigView creationConfig; u8 tileX, tileY, direction, creationMode, assignedSelector; } UnitPlacementConfigRequestView;
static inline BOOL z6(u32 unit) { return Unit_GetProperty(unit, 6) == 0; }
static inline BOOL nz4(u32 unit) { return Unit_GetProperty(unit, 4) != 0; }
static inline BOOL m8(u32 unit, u32 flagMask) { return (Unit_GetProperty(unit, 8) & flagMask) != 0; }
u32 Unit_FindOrCreateAndPlaceFromConfig(UnitPlacementConfigRequestView *placementRequest)
{
    u32 unit;
    s32 rosterSearchMissed;
    s32 rosterIndex;
    u32 placementDirection;
    u32 creationMode;
    s32 found;
    UnitPlacementCreationConfigView creationConfig;
    unit = 0;
    rosterSearchMissed = unit;
    if (placementRequest == 0) return 0;
    creationMode = placementRequest->creationMode;
    placementDirection = placementRequest->direction;
    switch (creationMode) {
    case 0:
        if (placementRequest->creationConfig.templateId == 0) {
            found = 0;
            unit = UnitRoster_GetArray();
            rosterIndex = 0;
            goto c1;
        b1:
            if (!z6(unit)) {
                if (!m8(unit, 8)) {
                    if (!m8(unit, 0x200)) {
                        if (!nz4(unit)) {
                            if (placementRequest->creationConfig.unitType == Unit_GetProperty(unit, 6)) {
                                found = 1;
                                goto d1;
                            }
                        }
                    }
                }
            }
            rosterIndex++;
            unit += 0x11c;
        c1:
            if (rosterIndex < 0x18) goto b1;
        d1:
            if (found != 0) goto end;
            rosterSearchMissed = 1;
            goto l1;
        } else {
            unit = Unit_FindByTemplate(placementRequest->creationConfig.templateId);
            if (unit == 0) return unit;
            goto end;
        }
    case 1:
    case 2:
    case 3:
    l1:
        unit = Unit_FindFreeRecord(1);
        if (unit == 0) return unit;
    l2:
        MI_CpuFill8(&creationConfig, 0, 0x1c);
        *(UnitPlacementConfigCopyWords *)&creationConfig = *(UnitPlacementConfigCopyWords *)placementRequest;
        creationConfig.unitFlags |= 0x10;
        Unit_InitRecord(unit, &creationConfig);
        if (m8(unit, 1) || m8(unit, 4)) Unit_RerollDuplicateName(unit, 1);
        if (rosterSearchMissed != 0) Unit_RerollDuplicateName(unit, 1);
        break;
    case 4:
        if (UnitData_GetProperty(unit, placementRequest->creationConfig.unitType, 0x8d) != 0) {
            placementDirection = unit;
            goto l1;
        }
        unit = Unit_FindFreeRecord(2);
        if (unit == 0) return unit;
        MI_CpuFill8(&creationConfig, rosterSearchMissed, 0x1c);
        *(UnitPlacementConfigCopyWords *)&creationConfig = *(UnitPlacementConfigCopyWords *)placementRequest;
        creationConfig.unitFlags |= 0x40;
        placementDirection = 0;
        Unit_InitRecord(unit, &creationConfig);
        break;
    default:
        break;
    }
end:
    ((Unit *)unit)->assignedSelector = placementRequest->assignedSelector;
    Unit_PlaceInBattle(unit, placementRequest->tileX, placementRequest->tileY, placementDirection);
    return unit;
}
