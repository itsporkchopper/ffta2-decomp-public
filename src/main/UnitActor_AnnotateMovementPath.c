#include "types.h"
#pragma opt_lifetimes off

extern u32 Unit_GetBattleSlotProperty(u32 unit, s32 propertyId);
extern void *UnitActor_GetUnit();
extern void Map_GetTileInfo(void *tileInfoOut, u32 tileX, u32 tileY);
extern s32 Map_GetTileHeightForMovementProfile(void *movementProfile, void *tileInfo);
extern u32 Unit_GetDataProperty(void *unit, u32 propertyId);
extern s32 abs(s32 value);
extern void *Battle_GetContext(void);
extern u32 UnitActorManager_FindActorCoveringTile(void *actorManager, u32 tileX, u32 tileY);
extern u32 Unit_GetProperty(void *unit, u32 propertyId);
extern s32 Unit_TestStateFlagOne(void *unit);
extern s32 Unit_HaveDifferentUnitFlagsBit0(void *firstUnit, void *secondUnit);
extern s32 Map_AreWorldPositionsSurfaceConnected(s16 sourceWorldX, s16 sourceWorldZ, s16 destinationWorldX, s16 destinationWorldZ, void *movementProfile);
extern void UnitActor_ConvertPathToAirborneCommands(void *s, void *movementCommands);

typedef struct {
    u32 a, tileFlags, c;
} MovementPathTileInfoWords;

typedef struct {
    u8 pad[0xc];
    u32 unit;
} MovementPathActorUnitPrefixView;

static inline BOOL bit20(void *unit)
{
    return (Unit_GetProperty(unit, 8) & 0x20) != 0;
}

void UnitActor_AnnotateMovementPath(MovementPathActorUnitPrefixView *actor, u8 *movementCommands, s32 currentTileX, s32 currentTileY, s32 useUnitDataMovementMode)
{
    u8 *movementCommand;
    s32 deltaTileX, deltaTileY;
    u32 movementMode;
    s32 convertToAirborneCommands;
    u8 *movementProfile;
    MovementPathTileInfoWords destinationTileInfo, currentTileInfo;
    u32 lastDirection;
    s32 currentMovementHeight, destinationMovementHeight, nonAdjacentStep;
    u8 destinationTileX, destinationTileY;

    movementProfile = (u8 *)Unit_GetBattleSlotProperty(actor->unit, 0x45);
    lastDirection = (u8)Unit_GetBattleSlotProperty((u32)UnitActor_GetUnit(actor), 0x30);
    Map_GetTileInfo(&currentTileInfo, currentTileX, currentTileY);
    currentMovementHeight = Map_GetTileHeightForMovementProfile(movementProfile, &currentTileInfo);
    convertToAirborneCommands = 0;
    movementMode = movementProfile[0];
    if (useUnitDataMovementMode != 0) {
        movementMode = Unit_GetDataProperty(UnitActor_GetUnit(actor), 0x5b);
    }
    movementCommand = movementCommands;
    goto cond;
body:
    destinationTileX = movementCommand[2];
    destinationTileY = movementCommand[3];
    nonAdjacentStep = 0;
    deltaTileX = (s8)(destinationTileX - currentTileX);
    deltaTileY = (s8)(destinationTileY - currentTileY);
    Map_GetTileInfo(&destinationTileInfo, destinationTileX, destinationTileY);
    destinationMovementHeight = Map_GetTileHeightForMovementProfile(movementProfile, &destinationTileInfo);
    if (deltaTileX == 0 && deltaTileY == 0 && movementMode != 3) {
        movementCommand[1] = (movementCommand == movementCommands) ? 0x50 : 0x51;
        movementCommand[0] = lastDirection;
        goto L54;
    }
    if (abs(deltaTileX) > 1 || abs(deltaTileY) > 1) {
        nonAdjacentStep = 1;
    }
    if (deltaTileX < 0) {
        movementCommand[0] = 1;
    } else if (deltaTileX > 0) {
        movementCommand[0] = 2;
    } else if (deltaTileY < 0) {
        movementCommand[0] = 3;
    } else if (deltaTileY > 0) {
        movementCommand[0] = 0;
    }
    lastDirection = movementCommand[0];
    switch (movementMode) {
    case 2:
        if (convertToAirborneCommands == 0) {
            if (UnitActorManager_FindActorCoveringTile((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, currentTileX, currentTileY) != 0) {
                void *coveringUnit = UnitActor_GetUnit();
                if (bit20(coveringUnit) || (Unit_TestStateFlagOne(coveringUnit) == 0 && Unit_HaveDifferentUnitFlagsBit0(UnitActor_GetUnit(actor), coveringUnit) != 0)) {
                    movementCommand[1] = 2;
                    convertToAirborneCommands = 1;
                }
            }
            if (movementProfile[1] == 4) {
                if (destinationTileInfo.tileFlags & 0x20000005) convertToAirborneCommands = 1;
            } else {
                if (destinationTileInfo.tileFlags & 0x20000215) convertToAirborneCommands = 1;
            }
        }
    case 0:
    case 1:
        if (movementProfile[1] == 4) {
            movementCommand[1] = nonAdjacentStep ? 0x20 : 0;
            if (movementMode == 2) {
                if (abs(destinationMovementHeight - currentMovementHeight) > 0x20) convertToAirborneCommands = 1;
            }
        } else if (nonAdjacentStep != 0) {
            if (movementMode != 2) {
                movementCommand[1] = 1;
            } else {
                movementCommand[1] = 0x10;
                convertToAirborneCommands = 1;
            }
        } else if (convertToAirborneCommands != 0) {
            movementCommand[1] = 0x11;
        } else if (Map_AreWorldPositionsSurfaceConnected(currentTileX * 32 + 0x10, currentTileY * 32 + 0x10, movementCommand[2] * 32 + 0x10, movementCommand[3] * 32 + 0x10, movementProfile) != 0) {
            movementCommand[1] = 0;
        } else if (abs((destinationMovementHeight - currentMovementHeight) / 16) <= 1) {
            movementCommand[1] = 2;
        } else if (movementMode != 2) {
            movementCommand[1] = 4;
        } else {
            movementCommand[1] = 0x10;
            convertToAirborneCommands = 1;
        }
        break;
    case 3:
        if (movementCommand == movementCommands) {
            movementCommand[1] = 0x30;
        } else if (movementCommand[5] == 0xff) {
            movementCommand[1] = 0x31;
        } else {
            movementCommand[1] = 0x32;
        }
        break;
    default:
        return;
    }
L54:
    currentMovementHeight = destinationMovementHeight;
    currentTileX = movementCommand[2];
    currentTileY = movementCommand[3];
    currentTileInfo = destinationTileInfo;
    movementCommand += 4;
cond:
    if (movementCommand[1] != 0xff) goto body;
    movementCommand[0] = lastDirection;
    if (convertToAirborneCommands != 0) {
        UnitActor_ConvertPathToAirborneCommands(actor, movementCommands);
    }
}
