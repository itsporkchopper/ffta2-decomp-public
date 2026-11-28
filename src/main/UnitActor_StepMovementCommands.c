#include "types.h"
#pragma opt_propagation off
#pragma opt_strength_reduction off


typedef struct UnitActorMovementCommand { u8 direction, opcode, destinationTileX, destinationTileY; } UnitActorMovementCommand;

#define U8(o) (*(u8 *)(actor + (o)))
#define S16(o) (*(s16 *)(actor + (o)))
#define U16(o) (*(u16 *)(actor + (o)))
#define S32(o) (*(s32 *)(actor + (o)))
#define FL(o) (*(float *)(actor + (o)))

extern s32 UnitActor_SwitchAnimation(void *actorManager, u8 *actor, s32 animationId, s32 direction, s32 e, s32 f, s32 g);
extern void UnitActor_SetAnimationPaused(u8 *actor, s32 paused);
extern void Sound_PlayBattleEffect();
extern void Map_GetTileInfo(void *tileInfoOut, s32 tileX, s32 tileY);
extern u8 *Unit_GetBattleSlotProperty(u8 *unit, s32 propertyId);
extern s32 Map_GetTileHeightForMovementProfile(void *movementProfile, void *tileInfo);
extern void Math_LerpVec3Fx8(void *positionOut, void *startPosition, void *endPosition, s32 weightFx8);
extern s32 Map_GetMovementSurfaceHeight(s32 worldX, s32 worldZ, void *movementProfile);
extern void SpriteAnim_SetFrame(void *animation, s32 frameIndex);
extern float _ffltu(u32 unsignedValue);
extern void Curve_EvaluatePointF32(void *pointOut, void *controlPoints, s32 controlPointCount, float curveParameter);
extern void UnitActor_PreloadAnimation(void *actorManager, u8 *actor, s32 animationId, s32 d);
extern void UnitActor_SetAnimationLooping(u8 *actor, s32 looping);
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_CalculateMovementClearanceHeight(void *actorManager, s32 tileX, s32 tileY, u8 *movingActor);
extern void VEC_Subtract(void *firstVector, void *secondVector, void *differenceOut);
extern s32 FX_DivS32(s32 numerator, s32 denominator);
extern void VEC_Add(void *firstVector, void *secondVector, void *sumOut);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern void *UnitActor_GetUnit(u8 *actor);
extern s32 Unit_GetMovementTileHeight(void *unit, s32 tileX, s32 tileY);
extern void Battle_SetUnitActionOrTransitionFlag(s32 x);
extern s32 Unit_UsesDelayedMovementTransitionEffect(void *unit);
extern s32 Efx_RequestDelayedUnitTransitionResource(void);
extern s32 Efx_RequestUnitTransitionResource(void);
extern s32 Efx_IsHandleReadyOrAbsent(s32 handle);
extern s32 Unit_GetProperty(void *unit, s32 propertyId);
extern void EfxPool_CreateInstanceWithInitialData(s32 handle, void *initialData, s32 initialDataSize);
extern void EfxPool_StartSequenceThunk(s32 handle, s32 sequenceSelector);
extern s32 Efx_IsHandleSequenceActive(s32 handle, s32 sequenceSelector);
extern s32 UnitActor_GetDirection(u8 *actor);

s32 UnitActor_StepMovementCommands(u8 *actorManager, u8 *actor)
{
    UnitActorMovementCommand *cmd;
    struct {
        u8 unitSlotIndexPlusOne;
        u8 pad10[3];
        u32 interpolatedStepPositionFx8[3];
        s32 l20;
        s32 l24;
        s32 l28;
        s32 l2c;
        s32 l30;
        s32 l34;
        float curvePositionXYZF32[3];
        s32 pad44;
        float arcDestinationWorldXF32;
        s32 pad4c;
        float arcDestinationWorldZF32;
        s32 pad54;
        u32 arcDestinationTileInfo[3];
        u32 interpolatedWalkPositionFx8[3];
        u32 walkDestinationTileInfo[3];
    } movementWorkspace;
    s32 repeatDispatchImmediately;
    s32 i, j, k, v;
    s32 n;
    u8 *movementProfile;
    float arcControlBaseHeightF32, arcDestinationHeightF32;
    s32 flag;

    cmd = (UnitActorMovementCommand *)(*(u8 **)(actor + 0x88) + U16(0x80) * 4);
top:
    repeatDispatchImmediately = 0;
    switch (cmd->opcode) {
    case 0:
    case 0x20:
        if (S16(0x84) == 0) {
            if (UnitActor_SwitchAnimation(actorManager, actor, 1, cmd->direction, 0, 0, 0) == 0) return 0;
            UnitActor_SetAnimationPaused(actor, 1);
            if (U16(0xda) & 4) Sound_PlayBattleEffect(0x2f);
            S32(0x8c) = S16(0x30) << 8;
            S32(0x90) = S16(0x32) << 8;
            S32(0x94) = S16(0x34) << 8;
            Map_GetTileInfo(movementWorkspace.walkDestinationTileInfo, cmd->destinationTileX, cmd->destinationTileY);
            movementProfile = Unit_GetBattleSlotProperty(*(u8 **)(actor + 0xc), 0x45);
            i = cmd->destinationTileX * 32 + 16;
            j = cmd->destinationTileY * 32 + 16;
            S32(0x98) = i << 8;
            v = Map_GetTileHeightForMovementProfile(movementProfile, movementWorkspace.walkDestinationTileInfo);
            S32(0x9c) = v << 8;
            S32(0xa0) = j << 8;
        }
        if (cmd->opcode == 0x20) {
            v = S16(0x82) >> 1;
            if (v <= 0) v = 0;
            S16(0x84) = S16(0x84) + v;
        } else {
            S16(0x84) = S16(0x84) + S16(0x82);
        }
        if (S16(0x84) >= 0x20) S16(0x84) = 0x20;
        movementProfile = Unit_GetBattleSlotProperty(*(u8 **)(actor + 0xc), 0x45);
        Math_LerpVec3Fx8(movementWorkspace.interpolatedWalkPositionFx8, actor + 0x8c, actor + 0x98, S16(0x84) << 3);
        S16(0x30) = (s32)movementWorkspace.interpolatedWalkPositionFx8[0] >> 8;
        if (movementProfile[1] == 4) v = (s32)movementWorkspace.interpolatedWalkPositionFx8[1] >> 8;
        else v = Map_GetMovementSurfaceHeight(S16(0x30), S16(0x34), movementProfile);
        S16(0x32) = v;
        S16(0x34) = (s32)movementWorkspace.interpolatedWalkPositionFx8[2] >> 8;
        v = S16(0x84) >> 4;
        if (U8(0x86) & 1) v += 2;
        SpriteAnim_SetFrame(*(u8 **)(*(u8 **)(actor + 0x74) + 0x10), v & 3);
        if (S16(0x84) >= 0x20) U8(0x87) = 0xff;
        break;
    case 1:
    case 2:
    case 4:
        switch (U8(0x87)) {
        case 0:
            if (cmd->opcode != 2) {
                if (UnitActor_SwitchAnimation(actorManager, actor, 3, cmd->direction, repeatDispatchImmediately, repeatDispatchImmediately, repeatDispatchImmediately) == 0) return 0;
                U8(0x87) = 1;
                S32(0x8c) = 6;
                break;
            }
            if (UnitActor_SwitchAnimation(actorManager, actor, 1, cmd->direction, repeatDispatchImmediately, repeatDispatchImmediately, repeatDispatchImmediately) == 0) return 0;
            S32(0x8c) = 0;
            if (U8(0x86) & 1) SpriteAnim_SetFrame(*(u8 **)(*(u8 **)(actor + 0x74) + 0x10), 3);
            else SpriteAnim_SetFrame(*(u8 **)(*(u8 **)(actor + 0x74) + 0x10), 1);
            /* fallthrough */
        case 1:
            if (S32(0x8c) > 0) {
                S32(0x8c) = S32(0x8c) - 1;
                break;
            }
            if (cmd->opcode != 2) {
                if (UnitActor_SwitchAnimation(actorManager, actor, 2, cmd->direction, 0, 0, 0) == 0) return 0;
            }
            U8(0x87) = 2;
            Map_GetTileInfo(movementWorkspace.arcDestinationTileInfo, cmd->destinationTileX, cmd->destinationTileY);
            v = Map_GetTileHeightForMovementProfile(Unit_GetBattleSlotProperty(*(u8 **)(actor + 0xc), 0x45), movementWorkspace.arcDestinationTileInfo);
            arcControlBaseHeightF32 = _ffltu(v);
            FL(0x9c) = 1.0f;
            FL(0xac) = 1.0f;
            arcDestinationHeightF32 = arcControlBaseHeightF32;
            FL(0xbc) = 1.0f;
            FL(0x90) = (float)S16(0x30);
            FL(0x94) = (float)S16(0x32);
            FL(0x98) = (float)S16(0x34);
            movementWorkspace.arcDestinationWorldXF32 = (float)(cmd->destinationTileX * 32 + 16);
            movementWorkspace.arcDestinationWorldZF32 = (float)(cmd->destinationTileY * 32 + 16);
            FL(0xa0) = FL(0x90) + (movementWorkspace.arcDestinationWorldXF32 - FL(0x90)) / 2.0f;
            FL(0xa8) = FL(0x98) + (movementWorkspace.arcDestinationWorldZF32 - FL(0x98)) / 2.0f;
            if (FL(0x94) > arcControlBaseHeightF32) arcControlBaseHeightF32 = FL(0x94);
            if (U8(0x86) & 2) FL(0xa4) = arcControlBaseHeightF32;
            else FL(0xa4) = 16.0f + arcControlBaseHeightF32;
            FL(0xb0) = (float)(cmd->destinationTileX * 32 + 16);
            FL(0xb8) = (float)(cmd->destinationTileY * 32 + 16);
            FL(0xb4) = arcDestinationHeightF32;
            {
                float (*controlPointZView)[4];
                float (*controlPointHeightView)[4];
                float (*controlPointXView)[4];
                v = 0;
                goto lc;
            lb:
                controlPointXView = (float (*)[4])(actor + 0x90);
                controlPointHeightView = (float (*)[4])(actor + 0x94);
                controlPointZView = (float (*)[4])(actor + 0x98);
                controlPointXView[v][0] = controlPointXView[v][0] / 100.0f;
                controlPointHeightView[v][0] = controlPointHeightView[v][0] / 100.0f;
                controlPointZView[v][0] = controlPointZView[v][0] / 100.0f;
                v++;
            lc:
                if (v < 3) goto lb;
            }
            S16(0x84) = 0;
            break;
        case 2:
            S16(0x84) = S16(0x84) + S16(0x82);
            if (S16(0x84) >= 0x20) S16(0x84) = 0x20;
            Curve_EvaluatePointF32(movementWorkspace.curvePositionXYZF32, actor + 0x90, 3, _ffltu(S16(0x84) * 3) / 32.0f);
            S16(0x30) = (s32)(100.0f * movementWorkspace.curvePositionXYZF32[0]);
            S16(0x32) = (s32)(100.0f * movementWorkspace.curvePositionXYZF32[1]);
            S16(0x34) = (s32)(100.0f * movementWorkspace.curvePositionXYZF32[2]);
            if (S16(0x84) >= 0x20) {
                if (cmd->opcode != 2) {
                    U8(0x87) = 3;
                } else {
                    U8(0x87) = 4;
                    S32(0x8c) = 0;
                    repeatDispatchImmediately = 1;
                }
            }
            break;
        case 3:
            if (UnitActor_SwitchAnimation(actorManager, actor, 3, cmd->direction, repeatDispatchImmediately, repeatDispatchImmediately, repeatDispatchImmediately) == 0) return 0;
            S32(0x8c) = 6;
            U8(0x87) = 4;
            break;
        case 4:
            if (S32(0x8c) > 0) S32(0x8c) = S32(0x8c) - 1;
            else U8(0x87) = 0xff;
            break;
        }
        break;
    case 0x10:
        switch (U8(0x87)) {
        case 0:
            if (UnitActor_SwitchAnimation(actorManager, actor, 3, cmd->direction, 0, 0, 0) == 0) return 0;
            UnitActor_PreloadAnimation(actorManager, actor, 5, 0);
            U8(0x87) = 1;
            U8(0x94) = 8;
            return 0;
        case 1:
            if (*(s32 *)(Battle_GetContext() + 0x3dd0) != 0) return 0;
            if (U8(0x94) != 0) {
                U8(0x94) = U8(0x94) - 1;
                return 0;
            }
            if (UnitActor_SwitchAnimation(actorManager, actor, 5, cmd->direction, 0, 0, 0) == 0) return 0;
            UnitActor_SetAnimationLooping(actor, 1);
            UnitActor_SetAnimationPaused(actor, 0);
            U8(0x87) = 2;
            S32(0x8c) = S16(0x32) << 12;
            S32(0x90) = 0x3000;
            Sound_PlayBattleEffect(0x30);
            return 0;
        case 2:
            S32(0x8c) = S32(0x8c) + S32(0x90);
            S16(0x32) = S32(0x8c) >> 12;
            if (S32(0x90) >= 0) {
                S32(0x90) = S32(0x90) - 410;
                return 0;
            }
            U8(0x94) = 8;
            U8(0x87) = 3;
            return 0;
        case 3:
            if (U8(0x94) != 0) {
                U8(0x94) = U8(0x94) - 1;
                return 0;
            }
            U8(0x87) = 4;
            S16(0x84) = 0;
            return 0;
        default:
            goto l_11;
        }
        break;
    case 0x11:
    case 0x12:
    l_11:
        if (S16(0x84) == 0) {
            j = 0;
            movementWorkspace.l2c = 0;
            movementWorkspace.l30 = S16(0x32) << 12;
            goto kc;
        kb:
            j++;
        kc:
            if (cmd[j].opcode != 0xff) goto kb;
            do {
                j--;
                movementWorkspace.l20 = (j * 32 + 16) << 12;
                flag = 0;
                movementWorkspace.l24 = UnitActor_CalculateMovementClearanceHeight(actorManager, cmd[j].destinationTileX, cmd[j].destinationTileY, actor) << 12;
                VEC_Subtract(&movementWorkspace.l20, &movementWorkspace.l2c, &movementWorkspace.l20);
                movementWorkspace.l20 = FX_DivS32(movementWorkspace.l20, j);
                v = FX_DivS32(movementWorkspace.l24, j);
                movementWorkspace.l24 = v;
                k = flag;
                for (;;) {
                    VEC_Add(&movementWorkspace.l2c, &movementWorkspace.l20, &movementWorkspace.l2c);
                    i = UnitActor_CalculateMovementClearanceHeight(actorManager, cmd[k].destinationTileX, cmd[k].destinationTileY, actor);
                    if (v < (i << 12)) {
                        flag = 0;
                        v = i << 12;
                    }
                    if (k < j) {
                        k++;
                        continue;
                    }
                    break;
                }
            } while (flag != 0);
            i = v >> 12;
            if (S16(0x32) < i) {
                U8(0x87) = 5;
                if (UnitActor_SwitchAnimation(actorManager, actor, 5, cmd->direction, 0, 0, 0) == 0) return 0;
                UnitActor_SetAnimationPaused(actor, 0);
                S16(0x84) = S16(0x84) + 1;
                MI_CpuFill8(actor + 0x8c, 0, 0x14);
                S32(0x8c) = S16(0x32) << 12;
                S32(0x90) = i << 12;
                Sound_PlayBattleEffect(0x32);
            } else {
                S32(0x8c) = S16(0x32) << 12;
                S32(0x90) = FX_DivS32(movementWorkspace.l24, 0x18);
                if (S32(0x90) < -410) S32(0x90) = -410;
                U16(0x94) = j + 1;
                U16(0x96) = 0;
                S32(0x98) = 0;
                S16(0x84) = 1;
                U8(0x87) = 4;
            }
        }
        switch (U8(0x87)) {
        case 4:
            if (S32(0x98) == 0) {
                if (UnitActor_SwitchAnimation(actorManager, actor, 5, cmd->direction, 0, 0, 0) == 0) return 0;
                UnitActor_SetAnimationPaused(actor, 1);
                S32(0x9c) = S16(0x30) << 8;
                S32(0xa0) = S16(0x32) << 8;
                S32(0xa4) = S16(0x34) << 8;
                i = cmd->destinationTileX * 32 + 16;
                j = cmd->destinationTileY * 32 + 16;
                S32(0xa8) = i << 8;
                S32(0xac) = S32(0xa0);
                S32(0xb0) = j << 8;
                S32(0x98) = 0;
                Sound_PlayBattleEffect(0x32, 0);
            }
            S32(0x8c) = S32(0x8c) + S32(0x90);
            S32(0x98) = S32(0x98) + S16(0x82);
            if (S32(0x98) >= 0x20) S32(0x98) = 0x20;
            Math_LerpVec3Fx8(movementWorkspace.interpolatedStepPositionFx8, actor + 0x9c, actor + 0xa8, S32(0x98) << 3);
            S16(0x30) = (s32)movementWorkspace.interpolatedStepPositionFx8[0] >> 8;
            j = movementWorkspace.interpolatedStepPositionFx8[1];
            S16(0x34) = (s32)movementWorkspace.interpolatedStepPositionFx8[2] >> 8;
            v = S32(0x8c) >> 12;
            i = (s32)(j << 8) >> 16;
            if (v < i) v = i;
            S16(0x32) = v;
            v = S32(0x98) >> 4;
            if (U8(0x86) & 1) v += 2;
            SpriteAnim_SetFrame(*(u8 **)(*(u8 **)(actor + 0x74) + 0x10), v & 3);
            if (S32(0x98) >= 0x20) {
                S32(0x98) = 0;
                S16(0x96) = S16(0x96) + 1;
                if (S16(0x96) >= S16(0x94)) {
                    if (cmd->opcode != 0x12) {
                        U8(0x87) = 0xff;
                    } else {
                        U8(0x87) = 6;
                        UnitActor_SetAnimationLooping(actor, 1);
                        UnitActor_SetAnimationPaused(actor, 0);
                        MI_CpuFill8(actor + 0x8c, 0, 0x14);
                        Sound_PlayBattleEffect(0x32);
                        S32(0x8c) = S16(0x32) << 12;
                        v = Unit_GetMovementTileHeight(UnitActor_GetUnit(actor), cmd->destinationTileX, cmd->destinationTileY);
                        S32(0x90) = (v << 12) + 0x18000;
                        if (S32(0x90) >= S32(0x8c)) S32(0x94) = 0x100;
                    }
                } else {
                    U16(0x80) = U16(0x80) + 1;
                    U8(0x86) = U8(0x86) ^ 1;
                }
            }
            break;
        case 5:
        case 6:
            if (S32(0x94) < 0x100) {
                if (S32(0x94) > 0x80) {
                    v = (0x100 - S32(0x94)) / 6;
                    if (v <= 0) v = 1;
                    S32(0x94) = S32(0x94) + v;
                } else {
                    v = S32(0x94) / 6;
                    if (v <= 0) v = 1;
                    S32(0x94) = S32(0x94) + v;
                    if (S32(0x94) > 0x80) Sound_PlayBattleEffect(0x32);
                }
                if (S32(0x94) > 0x100) S32(0x94) = 0x100;
                S16(0x32) = (S32(0x8c) + (S32(0x94) * (S32(0x90) - S32(0x8c)) >> 8)) >> 12;
                break;
            }
            if (U8(0x87) != 6) {
                S16(0x84) = 0;
                break;
            }
            if (UnitActor_SwitchAnimation(actorManager, actor, 2, cmd->direction, 0, 0, 0) == 0) return 0;
            U8(0x87) = 7;
            Sound_PlayBattleEffect(0x31);
            break;
        case 7:
            i = S32(0x90);
            j = i >> 12;
            v = Unit_GetMovementTileHeight(UnitActor_GetUnit(actor), cmd->destinationTileX, cmd->destinationTileY);
            S16(0x32) = j;
            if (v < (i >> 12)) {
                S32(0x90) = S32(0x90) + S32(0x98);
                S32(0x98) = S32(0x98) - 0x200;
                break;
            }
            S16(0x32) = v;
            if (UnitActor_SwitchAnimation(actorManager, actor, 3, cmd->direction, 0, 0, 0) == 0) return 0;
            U8(0x87) = 8;
            S32(0x9c) = 8;
            break;
        case 8:
            S32(0x9c) = S32(0x9c) - 1;
            if (S32(0x9c) <= 0) U8(0x87) = 0xff;
            break;
        }
        break;
    case 0x30:
        if (U8(0x87) == 0) {
            MI_CpuFill8(actor + 0x8c, repeatDispatchImmediately, 8);
            Battle_SetUnitActionOrTransitionFlag(1);
            if (Unit_UsesDelayedMovementTransitionEffect(UnitActor_GetUnit(actor)) != 0) S32(0x8c) = Efx_RequestDelayedUnitTransitionResource();
            else S32(0x8c) = Efx_RequestUnitTransitionResource();
            U8(0x87) = U8(0x87) + 1;
        } else if (U8(0x87) == 1) {
            if (U8(0x90) != 0) break;
            if (Efx_IsHandleReadyOrAbsent(S32(0x8c)) == 0) break;
            U8(0x90) = 1;
            movementWorkspace.unitSlotIndexPlusOne = Unit_GetProperty(UnitActor_GetUnit(actor), 2);
            U8(0x87) = U8(0x87) + 1;
            EfxPool_CreateInstanceWithInitialData(S32(0x8c), &movementWorkspace.unitSlotIndexPlusOne, 1);
            if (Unit_UsesDelayedMovementTransitionEffect(UnitActor_GetUnit(actor)) != 0) {
                U8(0x93) = 0x32;
                break;
            }
            EfxPool_StartSequenceThunk(S32(0x8c), 1);
            U8(0x87) = U8(0x87) + 1;
        } else if (U8(0x87) == 2) {
            if (U8(0x93) != 0) {
                U8(0x93) = U8(0x93) - 1;
                break;
            }
            EfxPool_StartSequenceThunk(S32(0x8c), 1);
            U8(0x87) = U8(0x87) + 1;
        } else {
            if (U8(0x91) == 0) {
                if (Efx_IsHandleSequenceActive(S32(0x8c), 1) != 0) break;
                U8(0x91) = 1;
                U8(0x93) = 0;
            }
            U8(0x87) = 0xff;
        }
        break;
    case 0x31:
        if (U8(0x87) == 0) {
            Unit_GetProperty(UnitActor_GetUnit(actor), 2);
            S16(0x30) = cmd->destinationTileX * 32 + 16;
            S16(0x34) = cmd->destinationTileY * 32 + 16;
            S16(0x32) = Unit_GetMovementTileHeight(UnitActor_GetUnit(actor), cmd->destinationTileX, cmd->destinationTileY);
            if (U8(0x93) < 2) {
                U8(0x93) = U8(0x93) + 1;
                break;
            }
            U8(0x87) = U8(0x87) + 1;
            EfxPool_StartSequenceThunk(S32(0x8c), 2);
        } else {
            if (Efx_IsHandleSequenceActive(S32(0x8c), 2) != 0) break;
            Battle_SetUnitActionOrTransitionFlag(0);
            U8(0x87) = 0xff;
        }
        break;
    case 0x32:
        repeatDispatchImmediately = 1;
        U16(0x80) = U16(0x80) + 1;
        cmd++;
        break;
    case 0x50:
    case 0x51:
        U8(0x87) = 0xff;
        S16(0x84) = 0;
        repeatDispatchImmediately = 1;
        U16(0x80) = U16(0x80) + 1;
        U8(0x87) = 0;
        cmd = (UnitActorMovementCommand *)(*(u8 **)(actor + 0x88) + U16(0x80) * 4);
        break;
    case 0xff:
        if (S16(0x84) == 0) {
            v = UnitActor_GetDirection(actor);
            if (UnitActor_SwitchAnimation(actorManager, actor, 1, v, 0, 0, 0) == 0) return 0;
            UnitActor_SetAnimationPaused(actor, 1);
            S16(0x84) = S16(0x84) + 1;
        }
        return 1;
    }
    if (repeatDispatchImmediately != 0) goto top;
    if (U8(0x87) >= 0xff) {
        U8(0x86) = U8(0x86) ^ 1;
        S16(0x84) = 0;
        U16(0x80) = U16(0x80) + 1;
        U8(0x87) = 0;
    }
    return 0;
}
