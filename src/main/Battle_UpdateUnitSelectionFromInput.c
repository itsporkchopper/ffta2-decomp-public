#include "pad.h"
#include "unit_actor.h"

extern s32 MapCursor_HasPositionSnapshotChanged(void);
extern void MapCursor_GetPositionSnapshot(u8 *x, u8 *y);
extern UnitActor *UnitActorManager_FindActorCoveringTile(s32 actorManager, s32 x, s32 y);
extern void Battle_SetUnitWindowSelectionFromUnit(s32 unit, s32 requestUnitSelection);
extern s32 MenuGraphics_GetSelectedUnit(void);
extern void Battle_PositionCursorAtUnit(s32 actorManager, s32 unit, s32 requestUnitSelection);
extern void MenuGraphics_RequestUnitStripScroll(s32 scrollMode);
extern s32 Unit_GetProperty(s32 unit, s32 propertyId);

static inline s32 chk(s32 id)
{
    return (Unit_GetProperty(id, 8) & 0x20) != 0;
}

s32 Battle_UpdateUnitSelectionFromInput(s32 actorManager, s32 currentSelectionUnit, s32 fallbackSelectionUnit, s32 unused, s32 d)
{
    u8 cursorTile[2];
    u32 pressedKeys, repeatKeys;
    s32 r;
    UnitActor *unitActor;

    pressedKeys = Pad_GetPressed();
    repeatKeys = Pad_GetRepeat();
    if (d != 0) pressedKeys = (u16)(pressedKeys | 0x100);
    if (((pressedKeys | repeatKeys) & 0x300) == 0) {
        if (MapCursor_HasPositionSnapshotChanged() != 0) {
            MapCursor_GetPositionSnapshot(&cursorTile[1], &cursorTile[0]);
            unitActor = UnitActorManager_FindActorCoveringTile(actorManager, cursorTile[1], cursorTile[0]);
            if (unitActor != 0) r = unitActor->unit;
            else r = 0;
            Battle_SetUnitWindowSelectionFromUnit(r, 1);
            return r;
        }
        return currentSelectionUnit;
    }
    if (currentSelectionUnit == 0) {
        Battle_PositionCursorAtUnit(actorManager, MenuGraphics_GetSelectedUnit(), 1);
        return fallbackSelectionUnit;
    }
    if (pressedKeys & 0x200) r = 1;
    else if (repeatKeys & 0x200) r = 3;
    else if (pressedKeys & 0x100) r = 2;
    else if (repeatKeys & 0x100) r = 4;
    MenuGraphics_RequestUnitStripScroll(r);
    r = MenuGraphics_GetSelectedUnit();
    if (currentSelectionUnit != r) {
        if (!chk(r)) Battle_PositionCursorAtUnit(actorManager, r, 0);
    }
    return r;
}
