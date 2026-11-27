#include "types.h"

typedef struct Q {
    u8 p0[0xc];
    s32 fc;
} Q;

extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern s32 MapCursor_HasPositionSnapshotChanged(void);
extern void MapCursor_GetPositionSnapshot(u8 *x, u8 *y);
extern Q *UnitActorManager_FindActorCoveringTile(s32 a, s32 x, s32 y);
extern void Battle_SetUnitWindowSelectionFromUnit(s32 a, s32 b);
extern s32 MenuGraphics_GetSelectedUnit(void);
extern void Battle_PositionCursorAtUnit(s32 a, s32 b, s32 c);
extern void MenuGraphics_RequestUnitStripScroll(s32 a);
extern s32 Unit_GetProperty(s32 a, s32 b);

static inline s32 chk(s32 id)
{
    return (Unit_GetProperty(id, 8) & 0x20) != 0;
}

s32 Battle_UpdateUnitSelectionFromInput(s32 a, s32 b, s32 c, s32 unused, s32 d)
{
    u8 xy[2];
    u32 k1, k2;
    s32 r;
    Q *p;

    k1 = Pad_GetPressed();
    k2 = Pad_GetRepeat();
    if (d != 0) k1 = (u16)(k1 | 0x100);
    if (((k1 | k2) & 0x300) == 0) {
        if (MapCursor_HasPositionSnapshotChanged() != 0) {
            MapCursor_GetPositionSnapshot(&xy[1], &xy[0]);
            p = UnitActorManager_FindActorCoveringTile(a, xy[1], xy[0]);
            if (p != 0) r = p->fc;
            else r = 0;
            Battle_SetUnitWindowSelectionFromUnit(r, 1);
            return r;
        }
        return b;
    }
    if (b == 0) {
        Battle_PositionCursorAtUnit(a, MenuGraphics_GetSelectedUnit(), 1);
        return c;
    }
    if (k1 & 0x200) r = 1;
    else if (k2 & 0x200) r = 3;
    else if (k1 & 0x100) r = 2;
    else if (k2 & 0x100) r = 4;
    MenuGraphics_RequestUnitStripScroll(r);
    r = MenuGraphics_GetSelectedUnit();
    if (b != r) {
        if (!chk(r)) Battle_PositionCursorAtUnit(a, r, 0);
    }
    return r;
}
