#include "battle_context.h"
#include "unit_actor_movement.h"
#pragma opt_propagation off
#pragma opt_strength_reduction off


extern s32 UnitActor_SwitchAnimation(void *actorManager, UnitActor *actor, s32 animationId, s32 direction, s32 skipFrameGraphicsPreload, s32 useAuxiliaryGraphicsBuffer, s32 secondaryLayerPaletteLoadingEnabled);
extern void UnitActor_SetAnimationPaused(UnitActor *actor, s32 paused);
extern void Sound_PlayBattleEffect();
extern void Map_GetTileInfo(void *tileInfoOut, s32 tileX, s32 tileY);
extern u8 *Unit_GetBattleSlotProperty(u8 *unit, s32 propertyId);
extern s32 Map_GetTileHeightForMovementProfile(void *movementProfile, void *tileInfo);
extern void Math_LerpVec3Fx8(void *positionOut, void *startPosition, void *endPosition, s32 weightFx8);
extern s32 Map_GetMovementSurfaceHeight(s32 worldX, s32 worldZ, void *movementProfile);
extern void SpriteAnim_SetFrame(SpriteAnimation *animation, s32 commandIndex);
extern float _ffltu(u32 unsignedValue);
extern void Curve_EvaluatePointF32(void *pointOut, void *controlPoints, s32 controlPointCount, float curveParameter);
extern void UnitActor_PreloadAnimation(void *actorManager, UnitActor *actor, s32 animationId, s32 skipFrameGraphicsPreload);
extern void UnitActor_SetAnimationLooping(UnitActor *actor, s32 looping);
extern BattleContext *Battle_GetContext(void);
extern s32 UnitActor_CalculateMovementClearanceHeight(void *actorManager, s32 tileX, s32 tileY, UnitActor *movingActor);
extern void VEC_Subtract(void *firstVector, void *secondVector, void *differenceOut);
extern s32 FX_DivS32(s32 numerator, s32 denominator);
extern void VEC_Add(void *firstVector, void *secondVector, void *sumOut);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern void *UnitActor_GetUnit(UnitActor *actor);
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
extern s32 UnitActor_GetDirection(UnitActor *actor);

s32 UnitActor_StepMovementCommands(u8 *actorManager, UnitActor *actor)
{
    UnitActorMovementCommand *movementCommand;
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

    movementCommand = (UnitActorMovementCommand *)(actor->movementPath + actor->unk_80 * 4);
top:
    repeatDispatchImmediately = 0;
    switch (movementCommand->opcode) {
    case 0:
    case 0x20:
        if (actor->unk_84 == 0) {
            if (UnitActor_SwitchAnimation(actorManager, actor, 1, movementCommand->direction, 0, 0, 0) == 0) return 0;
            UnitActor_SetAnimationPaused(actor, 1);
            if (actor->flags & 4) Sound_PlayBattleEffect(0x2f);
            actor->movementWork.s32s[0] = actor->worldX << 8;
            actor->movementWork.s32s[1] = actor->worldHeight << 8;
            actor->movementWork.s32s[2] = actor->worldZ << 8;
            Map_GetTileInfo(movementWorkspace.walkDestinationTileInfo, movementCommand->destinationTileX, movementCommand->destinationTileY);
            movementProfile = Unit_GetBattleSlotProperty((u8 *)actor->unit, 0x45);
            i = movementCommand->destinationTileX * 32 + 16;
            j = movementCommand->destinationTileY * 32 + 16;
            actor->movementWork.s32s[3] = i << 8;
            v = Map_GetTileHeightForMovementProfile(movementProfile, movementWorkspace.walkDestinationTileInfo);
            actor->movementWork.s32s[4] = v << 8;
            actor->movementWork.s32s[5] = j << 8;
        }
        if (movementCommand->opcode == 0x20) {
            v = actor->unk_82 >> 1;
            if (v <= 0) v = 0;
            actor->unk_84 = actor->unk_84 + v;
        } else {
            actor->unk_84 = actor->unk_84 + actor->unk_82;
        }
        if (actor->unk_84 >= 0x20) actor->unk_84 = 0x20;
        movementProfile = Unit_GetBattleSlotProperty((u8 *)actor->unit, 0x45);
        Math_LerpVec3Fx8(movementWorkspace.interpolatedWalkPositionFx8, &actor->movementWork.s32s[0], &actor->movementWork.s32s[3], actor->unk_84 << 3);
        actor->worldX = (s32)movementWorkspace.interpolatedWalkPositionFx8[0] >> 8;
        if (movementProfile[1] == 4) v = (s32)movementWorkspace.interpolatedWalkPositionFx8[1] >> 8;
        else v = Map_GetMovementSurfaceHeight(actor->worldX, actor->worldZ, movementProfile);
        actor->worldHeight = v;
        actor->worldZ = (s32)movementWorkspace.interpolatedWalkPositionFx8[2] >> 8;
        v = actor->unk_84 >> 4;
        if (actor->unk_86 & 1) v += 2;
        SpriteAnim_SetFrame(actor->animationEntry->animation, v & 3);
        if (actor->unk_84 >= 0x20) actor->unk_87 = 0xff;
        break;
    case 1:
    case 2:
    case 4:
        switch (actor->unk_87) {
        case 0:
            if (movementCommand->opcode != 2) {
                if (UnitActor_SwitchAnimation(actorManager, actor, 3, movementCommand->direction, repeatDispatchImmediately, repeatDispatchImmediately, repeatDispatchImmediately) == 0) return 0;
                actor->unk_87 = 1;
                actor->movementWork.s32s[0] = 6;
                break;
            }
            if (UnitActor_SwitchAnimation(actorManager, actor, 1, movementCommand->direction, repeatDispatchImmediately, repeatDispatchImmediately, repeatDispatchImmediately) == 0) return 0;
            actor->movementWork.s32s[0] = 0;
            if (actor->unk_86 & 1) SpriteAnim_SetFrame(actor->animationEntry->animation, 3);
            else SpriteAnim_SetFrame(actor->animationEntry->animation, 1);
            /* fallthrough */
        case 1:
            if (actor->movementWork.s32s[0] > 0) {
                actor->movementWork.s32s[0] = actor->movementWork.s32s[0] - 1;
                break;
            }
            if (movementCommand->opcode != 2) {
                if (UnitActor_SwitchAnimation(actorManager, actor, 2, movementCommand->direction, 0, 0, 0) == 0) return 0;
            }
            actor->unk_87 = 2;
            Map_GetTileInfo(movementWorkspace.arcDestinationTileInfo, movementCommand->destinationTileX, movementCommand->destinationTileY);
            v = Map_GetTileHeightForMovementProfile(Unit_GetBattleSlotProperty((u8 *)actor->unit, 0x45), movementWorkspace.arcDestinationTileInfo);
            arcControlBaseHeightF32 = _ffltu(v);
            actor->movementWork.f32s[4] = 1.0f;
            actor->movementWork.f32s[8] = 1.0f;
            arcDestinationHeightF32 = arcControlBaseHeightF32;
            actor->movementWork.f32s[12] = 1.0f;
            actor->movementWork.f32s[1] = (float)actor->worldX;
            actor->movementWork.f32s[2] = (float)actor->worldHeight;
            actor->movementWork.f32s[3] = (float)actor->worldZ;
            movementWorkspace.arcDestinationWorldXF32 = (float)(movementCommand->destinationTileX * 32 + 16);
            movementWorkspace.arcDestinationWorldZF32 = (float)(movementCommand->destinationTileY * 32 + 16);
            actor->movementWork.f32s[5] = actor->movementWork.f32s[1] + (movementWorkspace.arcDestinationWorldXF32 - actor->movementWork.f32s[1]) / 2.0f;
            actor->movementWork.f32s[7] = actor->movementWork.f32s[3] + (movementWorkspace.arcDestinationWorldZF32 - actor->movementWork.f32s[3]) / 2.0f;
            if (actor->movementWork.f32s[2] > arcControlBaseHeightF32) arcControlBaseHeightF32 = actor->movementWork.f32s[2];
            if (actor->unk_86 & 2) actor->movementWork.f32s[6] = arcControlBaseHeightF32;
            else actor->movementWork.f32s[6] = 16.0f + arcControlBaseHeightF32;
            actor->movementWork.f32s[9] = (float)(movementCommand->destinationTileX * 32 + 16);
            actor->movementWork.f32s[11] = (float)(movementCommand->destinationTileY * 32 + 16);
            actor->movementWork.f32s[10] = arcDestinationHeightF32;
            {
                float (*controlPointZView)[4];
                float (*controlPointHeightView)[4];
                float (*controlPointXView)[4];
                v = 0;
                goto lc;
            lb:
                controlPointXView = (float (*)[4])&actor->movementWork.f32s[1];
                controlPointHeightView = (float (*)[4])&actor->movementWork.f32s[2];
                controlPointZView = (float (*)[4])&actor->movementWork.f32s[3];
                controlPointXView[v][0] = controlPointXView[v][0] / 100.0f;
                controlPointHeightView[v][0] = controlPointHeightView[v][0] / 100.0f;
                controlPointZView[v][0] = controlPointZView[v][0] / 100.0f;
                v++;
            lc:
                if (v < 3) goto lb;
            }
            actor->unk_84 = 0;
            break;
        case 2:
            actor->unk_84 = actor->unk_84 + actor->unk_82;
            if (actor->unk_84 >= 0x20) actor->unk_84 = 0x20;
            Curve_EvaluatePointF32(movementWorkspace.curvePositionXYZF32, &actor->movementWork.f32s[1], 3, _ffltu(actor->unk_84 * 3) / 32.0f);
            actor->worldX = (s32)(100.0f * movementWorkspace.curvePositionXYZF32[0]);
            actor->worldHeight = (s32)(100.0f * movementWorkspace.curvePositionXYZF32[1]);
            actor->worldZ = (s32)(100.0f * movementWorkspace.curvePositionXYZF32[2]);
            if (actor->unk_84 >= 0x20) {
                if (movementCommand->opcode != 2) {
                    actor->unk_87 = 3;
                } else {
                    actor->unk_87 = 4;
                    actor->movementWork.s32s[0] = 0;
                    repeatDispatchImmediately = 1;
                }
            }
            break;
        case 3:
            if (UnitActor_SwitchAnimation(actorManager, actor, 3, movementCommand->direction, repeatDispatchImmediately, repeatDispatchImmediately, repeatDispatchImmediately) == 0) return 0;
            actor->movementWork.s32s[0] = 6;
            actor->unk_87 = 4;
            break;
        case 4:
            if (actor->movementWork.s32s[0] > 0) actor->movementWork.s32s[0] = actor->movementWork.s32s[0] - 1;
            else actor->unk_87 = 0xff;
            break;
        }
        break;
    case 0x10:
        switch (actor->unk_87) {
        case 0:
            if (UnitActor_SwitchAnimation(actorManager, actor, 3, movementCommand->direction, 0, 0, 0) == 0) return 0;
            UnitActor_PreloadAnimation(actorManager, actor, 5, 0);
            actor->unk_87 = 1;
            actor->movementWork.u8s[8] = 8;
            return 0;
        case 1:
            if (Battle_GetContext()->spriteResourceCache.pendingLoads != 0) return 0;
            if (actor->movementWork.u8s[8] != 0) {
                actor->movementWork.u8s[8] = actor->movementWork.u8s[8] - 1;
                return 0;
            }
            if (UnitActor_SwitchAnimation(actorManager, actor, 5, movementCommand->direction, 0, 0, 0) == 0) return 0;
            UnitActor_SetAnimationLooping(actor, 1);
            UnitActor_SetAnimationPaused(actor, 0);
            actor->unk_87 = 2;
            actor->movementWork.s32s[0] = actor->worldHeight << 12;
            actor->movementWork.s32s[1] = 0x3000;
            Sound_PlayBattleEffect(0x30);
            return 0;
        case 2:
            actor->movementWork.s32s[0] = actor->movementWork.s32s[0] + actor->movementWork.s32s[1];
            actor->worldHeight = actor->movementWork.s32s[0] >> 12;
            if (actor->movementWork.s32s[1] >= 0) {
                actor->movementWork.s32s[1] = actor->movementWork.s32s[1] - 410;
                return 0;
            }
            actor->movementWork.u8s[8] = 8;
            actor->unk_87 = 3;
            return 0;
        case 3:
            if (actor->movementWork.u8s[8] != 0) {
                actor->movementWork.u8s[8] = actor->movementWork.u8s[8] - 1;
                return 0;
            }
            actor->unk_87 = 4;
            actor->unk_84 = 0;
            return 0;
        default:
            goto l_11;
        }
        break;
    case 0x11:
    case 0x12:
    l_11:
        if (actor->unk_84 == 0) {
            j = 0;
            movementWorkspace.l2c = 0;
            movementWorkspace.l30 = actor->worldHeight << 12;
            goto kc;
        kb:
            j++;
        kc:
            if (movementCommand[j].opcode != 0xff) goto kb;
            do {
                j--;
                movementWorkspace.l20 = (j * 32 + 16) << 12;
                flag = 0;
                movementWorkspace.l24 = UnitActor_CalculateMovementClearanceHeight(actorManager, movementCommand[j].destinationTileX, movementCommand[j].destinationTileY, actor) << 12;
                VEC_Subtract(&movementWorkspace.l20, &movementWorkspace.l2c, &movementWorkspace.l20);
                movementWorkspace.l20 = FX_DivS32(movementWorkspace.l20, j);
                v = FX_DivS32(movementWorkspace.l24, j);
                movementWorkspace.l24 = v;
                k = flag;
                for (;;) {
                    VEC_Add(&movementWorkspace.l2c, &movementWorkspace.l20, &movementWorkspace.l2c);
                    i = UnitActor_CalculateMovementClearanceHeight(actorManager, movementCommand[k].destinationTileX, movementCommand[k].destinationTileY, actor);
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
            if (actor->worldHeight < i) {
                actor->unk_87 = 5;
                if (UnitActor_SwitchAnimation(actorManager, actor, 5, movementCommand->direction, 0, 0, 0) == 0) return 0;
                UnitActor_SetAnimationPaused(actor, 0);
                actor->unk_84 = actor->unk_84 + 1;
                MI_CpuFill8(actor->movementWork.u8s, 0, 0x14);
                actor->movementWork.s32s[0] = actor->worldHeight << 12;
                actor->movementWork.s32s[1] = i << 12;
                Sound_PlayBattleEffect(0x32);
            } else {
                actor->movementWork.s32s[0] = actor->worldHeight << 12;
                actor->movementWork.s32s[1] = FX_DivS32(movementWorkspace.l24, 0x18);
                if (actor->movementWork.s32s[1] < -410) actor->movementWork.s32s[1] = -410;
                actor->movementWork.u16s[4] = j + 1;
                actor->movementWork.u16s[5] = 0;
                actor->movementWork.s32s[3] = 0;
                actor->unk_84 = 1;
                actor->unk_87 = 4;
            }
        }
        switch (actor->unk_87) {
        case 4:
            if (actor->movementWork.s32s[3] == 0) {
                if (UnitActor_SwitchAnimation(actorManager, actor, 5, movementCommand->direction, 0, 0, 0) == 0) return 0;
                UnitActor_SetAnimationPaused(actor, 1);
                actor->movementWork.s32s[4] = actor->worldX << 8;
                actor->movementWork.s32s[5] = actor->worldHeight << 8;
                actor->movementWork.s32s[6] = actor->worldZ << 8;
                i = movementCommand->destinationTileX * 32 + 16;
                j = movementCommand->destinationTileY * 32 + 16;
                actor->movementWork.s32s[7] = i << 8;
                actor->movementWork.s32s[8] = actor->movementWork.s32s[5];
                actor->movementWork.s32s[9] = j << 8;
                actor->movementWork.s32s[3] = 0;
                Sound_PlayBattleEffect(0x32, 0);
            }
            actor->movementWork.s32s[0] = actor->movementWork.s32s[0] + actor->movementWork.s32s[1];
            actor->movementWork.s32s[3] = actor->movementWork.s32s[3] + actor->unk_82;
            if (actor->movementWork.s32s[3] >= 0x20) actor->movementWork.s32s[3] = 0x20;
            Math_LerpVec3Fx8(movementWorkspace.interpolatedStepPositionFx8, &actor->movementWork.s32s[4], &actor->movementWork.s32s[7], actor->movementWork.s32s[3] << 3);
            actor->worldX = (s32)movementWorkspace.interpolatedStepPositionFx8[0] >> 8;
            j = movementWorkspace.interpolatedStepPositionFx8[1];
            actor->worldZ = (s32)movementWorkspace.interpolatedStepPositionFx8[2] >> 8;
            v = actor->movementWork.s32s[0] >> 12;
            i = (s32)(j << 8) >> 16;
            if (v < i) v = i;
            actor->worldHeight = v;
            v = actor->movementWork.s32s[3] >> 4;
            if (actor->unk_86 & 1) v += 2;
            SpriteAnim_SetFrame(actor->animationEntry->animation, v & 3);
            if (actor->movementWork.s32s[3] >= 0x20) {
                actor->movementWork.s32s[3] = 0;
                actor->movementWork.s16s[5] = actor->movementWork.s16s[5] + 1;
                if (actor->movementWork.s16s[5] >= actor->movementWork.s16s[4]) {
                    if (movementCommand->opcode != 0x12) {
                        actor->unk_87 = 0xff;
                    } else {
                        actor->unk_87 = 6;
                        UnitActor_SetAnimationLooping(actor, 1);
                        UnitActor_SetAnimationPaused(actor, 0);
                        MI_CpuFill8(actor->movementWork.u8s, 0, 0x14);
                        Sound_PlayBattleEffect(0x32);
                        actor->movementWork.s32s[0] = actor->worldHeight << 12;
                        v = Unit_GetMovementTileHeight(UnitActor_GetUnit(actor), movementCommand->destinationTileX, movementCommand->destinationTileY);
                        actor->movementWork.s32s[1] = (v << 12) + 0x18000;
                        if (actor->movementWork.s32s[1] >= actor->movementWork.s32s[0]) actor->movementWork.s32s[2] = 0x100;
                    }
                } else {
                    actor->unk_80 = actor->unk_80 + 1;
                    actor->unk_86 = actor->unk_86 ^ 1;
                }
            }
            break;
        case 5:
        case 6:
            if (actor->movementWork.s32s[2] < 0x100) {
                if (actor->movementWork.s32s[2] > 0x80) {
                    v = (0x100 - actor->movementWork.s32s[2]) / 6;
                    if (v <= 0) v = 1;
                    actor->movementWork.s32s[2] = actor->movementWork.s32s[2] + v;
                } else {
                    v = actor->movementWork.s32s[2] / 6;
                    if (v <= 0) v = 1;
                    actor->movementWork.s32s[2] = actor->movementWork.s32s[2] + v;
                    if (actor->movementWork.s32s[2] > 0x80) Sound_PlayBattleEffect(0x32);
                }
                if (actor->movementWork.s32s[2] > 0x100) actor->movementWork.s32s[2] = 0x100;
                actor->worldHeight = (actor->movementWork.s32s[0] + (actor->movementWork.s32s[2] * (actor->movementWork.s32s[1] - actor->movementWork.s32s[0]) >> 8)) >> 12;
                break;
            }
            if (actor->unk_87 != 6) {
                actor->unk_84 = 0;
                break;
            }
            if (UnitActor_SwitchAnimation(actorManager, actor, 2, movementCommand->direction, 0, 0, 0) == 0) return 0;
            actor->unk_87 = 7;
            Sound_PlayBattleEffect(0x31);
            break;
        case 7:
            i = actor->movementWork.s32s[1];
            j = i >> 12;
            v = Unit_GetMovementTileHeight(UnitActor_GetUnit(actor), movementCommand->destinationTileX, movementCommand->destinationTileY);
            actor->worldHeight = j;
            if (v < (i >> 12)) {
                actor->movementWork.s32s[1] = actor->movementWork.s32s[1] + actor->movementWork.s32s[3];
                actor->movementWork.s32s[3] = actor->movementWork.s32s[3] - 0x200;
                break;
            }
            actor->worldHeight = v;
            if (UnitActor_SwitchAnimation(actorManager, actor, 3, movementCommand->direction, 0, 0, 0) == 0) return 0;
            actor->unk_87 = 8;
            actor->movementWork.s32s[4] = 8;
            break;
        case 8:
            actor->movementWork.s32s[4] = actor->movementWork.s32s[4] - 1;
            if (actor->movementWork.s32s[4] <= 0) actor->unk_87 = 0xff;
            break;
        }
        break;
    case 0x30:
        if (actor->unk_87 == 0) {
            MI_CpuFill8(actor->movementWork.u8s, repeatDispatchImmediately, 8);
            Battle_SetUnitActionOrTransitionFlag(1);
            if (Unit_UsesDelayedMovementTransitionEffect(UnitActor_GetUnit(actor)) != 0) actor->movementWork.s32s[0] = Efx_RequestDelayedUnitTransitionResource();
            else actor->movementWork.s32s[0] = Efx_RequestUnitTransitionResource();
            actor->unk_87 = actor->unk_87 + 1;
        } else if (actor->unk_87 == 1) {
            if (actor->movementWork.u8s[4] != 0) break;
            if (Efx_IsHandleReadyOrAbsent(actor->movementWork.s32s[0]) == 0) break;
            actor->movementWork.u8s[4] = 1;
            movementWorkspace.unitSlotIndexPlusOne = Unit_GetProperty(UnitActor_GetUnit(actor), 2);
            actor->unk_87 = actor->unk_87 + 1;
            EfxPool_CreateInstanceWithInitialData(actor->movementWork.s32s[0], &movementWorkspace.unitSlotIndexPlusOne, 1);
            if (Unit_UsesDelayedMovementTransitionEffect(UnitActor_GetUnit(actor)) != 0) {
                actor->movementWork.u8s[7] = 0x32;
                break;
            }
            EfxPool_StartSequenceThunk(actor->movementWork.s32s[0], 1);
            actor->unk_87 = actor->unk_87 + 1;
        } else if (actor->unk_87 == 2) {
            if (actor->movementWork.u8s[7] != 0) {
                actor->movementWork.u8s[7] = actor->movementWork.u8s[7] - 1;
                break;
            }
            EfxPool_StartSequenceThunk(actor->movementWork.s32s[0], 1);
            actor->unk_87 = actor->unk_87 + 1;
        } else {
            if (actor->movementWork.u8s[5] == 0) {
                if (Efx_IsHandleSequenceActive(actor->movementWork.s32s[0], 1) != 0) break;
                actor->movementWork.u8s[5] = 1;
                actor->movementWork.u8s[7] = 0;
            }
            actor->unk_87 = 0xff;
        }
        break;
    case 0x31:
        if (actor->unk_87 == 0) {
            Unit_GetProperty(UnitActor_GetUnit(actor), 2);
            actor->worldX = movementCommand->destinationTileX * 32 + 16;
            actor->worldZ = movementCommand->destinationTileY * 32 + 16;
            actor->worldHeight = Unit_GetMovementTileHeight(UnitActor_GetUnit(actor), movementCommand->destinationTileX, movementCommand->destinationTileY);
            if (actor->movementWork.u8s[7] < 2) {
                actor->movementWork.u8s[7] = actor->movementWork.u8s[7] + 1;
                break;
            }
            actor->unk_87 = actor->unk_87 + 1;
            EfxPool_StartSequenceThunk(actor->movementWork.s32s[0], 2);
        } else {
            if (Efx_IsHandleSequenceActive(actor->movementWork.s32s[0], 2) != 0) break;
            Battle_SetUnitActionOrTransitionFlag(0);
            actor->unk_87 = 0xff;
        }
        break;
    case 0x32:
        repeatDispatchImmediately = 1;
        actor->unk_80 = actor->unk_80 + 1;
        movementCommand++;
        break;
    case 0x50:
    case 0x51:
        actor->unk_87 = 0xff;
        actor->unk_84 = 0;
        repeatDispatchImmediately = 1;
        actor->unk_80 = actor->unk_80 + 1;
        actor->unk_87 = 0;
        movementCommand = (UnitActorMovementCommand *)(actor->movementPath + actor->unk_80 * 4);
        break;
    case 0xff:
        if (actor->unk_84 == 0) {
            v = UnitActor_GetDirection(actor);
            if (UnitActor_SwitchAnimation(actorManager, actor, 1, v, 0, 0, 0) == 0) return 0;
            UnitActor_SetAnimationPaused(actor, 1);
            actor->unk_84 = actor->unk_84 + 1;
        }
        return 1;
    }
    if (repeatDispatchImmediately != 0) goto top;
    if (actor->unk_87 >= 0xff) {
        actor->unk_86 = actor->unk_86 ^ 1;
        actor->unk_84 = 0;
        actor->unk_80 = actor->unk_80 + 1;
        actor->unk_87 = 0;
    }
    return 0;
}
