#include "types.h"
extern u32 Unit_IsFlagFiveSet(u32 unit);
extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern void Dir_GetDelta(s32 direction, s8 *deltaXOut, s8 *deltaYOut);
extern s32 Dir_FromDelta(s32 deltaX, s32 deltaY);
extern void Battle_RestoreTemporaryUnitPositions(void *positionOverrideWorkspace);
extern s32 Unit_CanBeDisplacedToTile(u32 unit, s32 originTileX, s32 originTileY, s32 destinationTileX, s32 destinationTileY);
extern s32 BattleScript_CallUnitDisplacementHook(void *scriptContext, u32 sourceUnit, u32 displacedUnit);
extern u8 *Unit_GetProperty(u32 unit, u32 propertyId);
extern s32 BattleSlot_GetProperty(void *battleSlot, u32 propertyId);
extern s32 Map_AreWorldPositionsSurfaceConnected(s16 originWorldX, s16 originWorldY, s16 destinationWorldX, s16 destinationWorldY, u32 surfaceContext);
extern s32 Map_GetMovementSurfaceHeight(s16 worldX, s16 worldY, u32 surfaceContext);
extern s32 abs(s32 a);
extern u32 Map_GetMaskedTileFlags(u32 tileX, u32 tileY);
extern s16 BattleCalc_CallFunction(void *calculationContext, u32 programClassIndex, u32 functionIndex, const void *argumentFormat, u32 d, u32 e, u32 f);
extern u32 Unit_TestFlagSafe(u32 unit, u32 k);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern void Unit_SetFlag(u32 unit, u32 flagIndex, u32 enabled);
extern u32 Unit_CanTriggerEquipmentRecovery(u32 unit);
extern void Unit_RecordEquipmentRecoveryUse(u32 unit);
extern void Battle_QueueUnitTileInteractions(void *battleContext, u32 resultWorkContext, u32 unit);
extern s32 BattleScript_CallEntryFunctionWithArguments(void *p, u32 e, u32 id, u32 d, u32 a, u32 b, u32 c, s32 f);
extern void Battle_ApplySwappedSavedUnitPositions(void *positionOverrideWorkspace);
extern const u8 gBattleHeightChangeValueQueryArgumentFormat[];
extern const u8 gBattleHeightChangeApplyValueArgumentFormat[];

typedef struct { u8 t; u8 op; s16 v; } Sub;
typedef struct {
    u8 pad0[4];
    u16 presentationFlags;
    u16 pad6;
    u16 cnt : 8;
    u16 hi : 8;
    u16 padA;
    Sub s[11];
} DisplacementPresentationView;
typedef struct {
    u8 pad[0x1a];
    u8 presentationCount : 4;
    u8 hi : 4;
    u8 pad1b[0x60 - 0x1b];
    DisplacementPresentationView presentations[4];
    u8 pad140[4];
    u16 h144;
    u16 pad146;
    u16 lo148 : 8;
    u16 hi148 : 8;
    u16 pad14a;
    u8 b14c;
    u8 b14d;
    s16 heightChangeValue;
    u8 pad150[0x15c - 0x150];
    u8 c15c[0xc];
    u8 c168[0xc];
    u8 displacedTileX;
    u8 displacedTileY;
} DisplacementUnitResultView;

static inline BOOL nz(s32 f)
{
    switch (f) { default: return 1; case 0: return 0; }
}

s32 Battle_TryDisplaceUnitAndApplyHeightChangeEffects(u8 *battleContext, s32 referenceTileX, s32 referenceTileY, u16 abilityId, u32 sourceUnit, u32 displacedUnit, DisplacementUnitResultView *unitResult, u32 resultWorkContext, u32 previewMode, u8 explicitDirection, s32 useExplicitDirection, s32 entryScriptHookDisabled, void *positionOverrideWorkspace)
{
    s32 result;
    u32 v1c;
    u32 originalTileX;
    u32 originalTileY;
    u32 destinationTileYByte;
    s8 directionDeltaX;
    s8 directionDeltaY;
    s32 destinationTileX;
    s32 destinationTileY;
    s32 presentationIndex;
    u8 *displacedBattleSlot;
    u32 surfaceContext;
    s16 originWorldX;
    s16 destinationWorldX;
    s16 destinationWorldY;
    s16 originWorldY;
    u32 destinationTileXByte;
    s32 heightDifference;
    u32 flag;
    s32 rr;
    s32 w;

    result = 0;
    v1c = Unit_IsFlagFiveSet(displacedUnit);
    originalTileX = (u8)Unit_GetBattleSlotProperty(displacedUnit, 0x2e);
    originalTileY = (u8)Unit_GetBattleSlotProperty(displacedUnit, 0x2f);
    if (useExplicitDirection != 0) {
        Dir_GetDelta(explicitDirection, &directionDeltaX, &directionDeltaY);
    } else {
        directionDeltaX = originalTileX - referenceTileX;
        directionDeltaY = originalTileY - referenceTileY;
        Dir_GetDelta(Dir_FromDelta(directionDeltaX, directionDeltaY), &directionDeltaX, &directionDeltaY);
    }
    destinationTileX = (s8)(u8)(originalTileX + directionDeltaX);
    destinationTileY = (s8)(u8)(originalTileY + directionDeltaY);
    Battle_RestoreTemporaryUnitPositions(positionOverrideWorkspace);
    if (Unit_CanBeDisplacedToTile(displacedUnit, (s8)originalTileX, (s8)originalTileY, destinationTileX, destinationTileY) != 0) {
        destinationTileXByte = (u8)destinationTileX;
        presentationIndex = unitResult->presentationCount - 1;
        if (presentationIndex < 0) presentationIndex = 0;
        destinationTileYByte = (u8)destinationTileY;
        unitResult->displacedTileX = destinationTileXByte;
        unitResult->displacedTileY = destinationTileYByte;
        unitResult->presentations[presentationIndex].presentationFlags |= 0x400;
        if (BattleScript_CallUnitDisplacementHook(battleContext + 0x94 + 0xc400, sourceUnit, displacedUnit) != 0) {
            *(u32 *)(battleContext + 0xc930) |= 8;
        }
        displacedBattleSlot = Unit_GetProperty(displacedUnit, 1);
        surfaceContext = Unit_GetBattleSlotProperty(displacedUnit, 0x45);
        originWorldX = (s16)((BattleSlot_GetProperty(displacedBattleSlot, 0x2e) << 5) + 0x10);
        w = BattleSlot_GetProperty(displacedBattleSlot, 0x2f);
        destinationWorldX = (s16)((destinationTileX << 5) + 0x10);
        destinationWorldY = (s16)((destinationTileY << 5) + 0x10);
        originWorldY = (s16)((w << 5) + 0x10);
        if (Map_AreWorldPositionsSurfaceConnected(originWorldX, originWorldY, destinationWorldX, destinationWorldY, surfaceContext) == 0) {
            heightDifference = Map_GetMovementSurfaceHeight(destinationWorldX, destinationWorldY, surfaceContext);
            heightDifference = abs(heightDifference - Map_GetMovementSurfaceHeight(originWorldX, originWorldY, surfaceContext));
            flag = (Map_GetMaskedTileFlags(destinationTileXByte, destinationTileYByte) & 2) ? 1 : 0;
            unitResult->heightChangeValue = BattleCalc_CallFunction(battleContext + 0x6c + 0xc400, 4, 0x4000, gBattleHeightChangeValueQueryArgumentFormat, displacedUnit, heightDifference / 16, flag);
            if (unitResult->heightChangeValue != 0) {
                rr = Unit_TestFlagSafe(displacedUnit, 1);
                unitResult->h144 |= 1;
                unitResult->lo148 = 1;
                unitResult->b14d = 1;
                unitResult->b14c = 1;
                MI_CpuFill8(battleContext + 0x4c0 + 0xc000, 0, 0xc);
                MI_CpuFill8(battleContext + 0xb4 + 0xc400, 0, 0xc);
                BattleCalc_CallFunction(battleContext + 0x6c + 0xc400, 0, 0x4002, gBattleHeightChangeApplyValueArgumentFormat, displacedUnit, unitResult->heightChangeValue, previewMode);
                MI_CpuCopy8(battleContext + 0xb4 + 0xc400, unitResult->c15c, 0xc);
                MI_CpuCopy8(battleContext + 0x4c0 + 0xc000, unitResult->c168, 0xc);
                flag = 0;
                if (rr == 0) {
                    w = Unit_TestFlagSafe(displacedUnit, 1);
                    if (w != 0) flag = 1;
                }
                if (nz(flag)) {
                    if (v1c != 0) {
                        Unit_SetFlag(displacedUnit, 5, 0);
                    } else if (Unit_CanTriggerEquipmentRecovery(displacedUnit) != 0) {
                        Unit_RecordEquipmentRecoveryUse(displacedUnit);
                        v1c = 1;
                    }
                    result = v1c;
                }
            }
        }
        displacedBattleSlot[8] = destinationTileXByte;
        displacedBattleSlot[9] = destinationTileYByte;
        Battle_QueueUnitTileInteractions(battleContext, resultWorkContext, displacedUnit);
        rr = 0;
        if (entryScriptHookDisabled == 0) {
            rr = BattleScript_CallEntryFunctionWithArguments(battleContext + 0x94 + 0xc400, sourceUnit, displacedUnit, abilityId, 0, 0x1000, 0, -1);
        }
        if (rr != 0) {
            *(u32 *)(battleContext + 0xc930) |= 8;
        }
    }
    Battle_ApplySwappedSavedUnitPositions(positionOverrideWorkspace);
    return result;
}
