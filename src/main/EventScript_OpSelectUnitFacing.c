#include "event_script_context.h"
extern u32 Unit_ResolveSelector(u32 selector);
extern void Unit_GetTilePosition(u32 unit, u8 *tileXOut, u8 *tileYOut);
extern u32 EventScript_GetEntryDataHeaderValue(u32 headerValueSelector);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern u32 Unit_GetSavedBattleSlotDirection(u32 i);
extern u32 EventScript_GetDirectionTowardTile(u32 unit, u32 targetTileX, u32 targetTileY);
extern u32 EventScript_QueueUnitTurn(u32 unit, u32 direction);
#pragma opt_lifetimes off
static inline s32 z(u32 unit) { return Unit_GetProperty(unit, 6) == 0; }
s32 EventScript_OpSelectUnitFacing(EventScriptContext *opcodeContext, u8 *command) {
    u32 unit;
    u32 direction;
    u32 faceTargetTile;
    u32 t;
    u8 targetTile[2];
    direction = 0; faceTargetTile = 0;
    unit = Unit_ResolveSelector(command[3]);
    switch (command[2]) {
    case 0:
        t = Unit_ResolveSelector(command[4]);
        if (t == 0) return 0x10;
        Unit_GetTilePosition(t, &targetTile[1], &targetTile[0]);
        faceTargetTile = 1;
        break;
    case 1:
        faceTargetTile = 1;
        targetTile[1] = command[4] & 0xf;
        targetTile[0] = (command[4] >> 4) & 0xf;
        break;
    case 2:
        direction = (u8)EventScript_GetEntryDataHeaderValue(direction);
        break;
    case 3:
        t = (u8)Unit_GetProperty(unit, 2);
        if (t != 0) direction = Unit_GetSavedBattleSlotDirection((u8)(t - 1));
        break;
    }
    if (faceTargetTile != 0) direction = EventScript_GetDirectionTowardTile(unit, targetTile[1], targetTile[0]);
    unit = EventScript_QueueUnitTurn(unit, direction);
    if (z(unit)) return 0x10;
    opcodeContext->waitValue = unit;
    return 0x1c;
}
