#include "battle_context.h"
#include "map_projection.h"

typedef struct UnitActorCameraTrackingWaitPrefix {
    u8 p0[0xc];
    void (*waitCallback)(s32 a);
} UnitActorCameraTrackingWaitPrefix;

typedef struct UnitActorCameraTrackingVectorFx12 { s32 x, y, z; } UnitActorCameraTrackingVectorFx12;

typedef struct UnitActorCameraTrackingWorkspace {
    u8 actorTileY, actorTileX;
    s16 currentViewY, currentViewX;
    union {
        s16 actorWorldPosition[3];
        struct { s16 actorWorldX, projectionHeight, actorWorldZ; };
    };
    union {
        s16 targetViewPosition[3];
        struct { s16 targetViewX, targetViewY, targetViewDepth; };
    };
    u8 pad12[2];
    s32 cameraDeltaFx12[3];
    UnitActorCameraTrackingVectorFx12 initialViewPositionFx12;
    UnitActorCameraTrackingVectorFx12 initialTargetViewPositionFx12;
    s32 lookAtMovementState[12];
} UnitActorCameraTrackingWorkspace;

extern void Map_GetViewPosition(s16 *viewXOut, s16 *viewYOut);
extern BattleContext *Battle_GetContext(void);
extern s32 UnitActor_GetUnit(UnitActor *actor);
extern void UnitActor_QueueStateAnimationByUnit(u8 *actorManager, s32 unit, s32 pauseAtFirstFrame);
extern void UnitActor_GetTilePosition(UnitActor *actor, u8 *tileXOut, u8 *tileYOut);
extern s32 Dir_FromDelta(s32 deltaX, s32 deltaY);
extern void UnitActor_QueueTurnByUnit(s32 unit, s32 targetDirection, s32 turnStepDelay);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *actorManager, s32 unit);
extern s32 UnitActorManager_StepActorMovement(s32 actorManager, UnitActor *actor);
extern void Quaternion_InitializeLookAtInterpolation(s32 *lookAtState, UnitActorCameraTrackingVectorFx12 *targetPositionFx12, UnitActorCameraTrackingVectorFx12 *currentPositionFx12, s32 orientationInterpolationFactorFx12, s32 movementStepDistanceFx12);
extern void VEC_Subtract(s32 *leftVector, s32 *rightVector, s32 *differenceOut);
extern s32 VEC_Mag(s32 *vector);
extern s32 Quaternion_StepLookAtMovementFx32(s32 *lookAtState, s32 arrivalDistanceFx12);
extern void Map_SetViewPosition(s32 viewX, s32 viewY);

void UnitActor_RunMovementWithCameraTracking(s32 actorManager, UnitActor *actor, u8 *movementCommands, s32 movementStepIncrement, UnitActorCameraTrackingWaitPrefix *waitContext)
{
    UnitActorCameraTrackingWorkspace cameraTrackingWorkspace;
    s32 cameraInterpolationInitialized, cameraTargetReached, movementStepComplete, initialFacingDirection;
    BattleContext *battleContext;
    u16 actorWorldXHalfword, t1;

    actor->unk_82 = movementStepIncrement;
    actor->unk_80 = 0;
    actor->unk_84 = 0;
    actor->movementPending = 1;
    actor->unk_86_0 = 0;
    Map_GetViewPosition(&cameraTrackingWorkspace.currentViewX, &cameraTrackingWorkspace.currentViewY);
    battleContext = Battle_GetContext();
    UnitActor_QueueStateAnimationByUnit((u8 *)&battleContext->actorManager, UnitActor_GetUnit(actor), 1);
    UnitActor_GetTilePosition(actor, &cameraTrackingWorkspace.actorTileX, &cameraTrackingWorkspace.actorTileY);
    initialFacingDirection = Dir_FromDelta((s8)(movementCommands[2] - cameraTrackingWorkspace.actorTileX), (s8)(movementCommands[3] - cameraTrackingWorkspace.actorTileY));
    UnitActor_QueueTurnByUnit(UnitActor_GetUnit(actor), initialFacingDirection, 4);
    for (;;) {
        battleContext = Battle_GetContext();
        if (UnitActor_IsQueueEmptyByUnit((u8 *)&battleContext->actorManager, UnitActor_GetUnit(actor)) != 0) break;
        waitContext->waitCallback(1);
    }
    cameraInterpolationInitialized = 0;
    for (;;) {
        actor->movementPath = movementCommands;
        movementStepComplete = UnitActorManager_StepActorMovement(actorManager, actor);
        actor->movementPath = 0;
        actorWorldXHalfword = actor->worldXBits;
        cameraTrackingWorkspace.projectionHeight = actor->worldHeightBits;
        cameraTrackingWorkspace.actorWorldX = actorWorldXHalfword;
        cameraTrackingWorkspace.actorWorldZ = actor->worldZBits;
        cameraTrackingWorkspace.projectionHeight = Map_GetSurfaceHeightAtWorldPosition(cameraTrackingWorkspace.actorWorldX, cameraTrackingWorkspace.actorWorldZ);
        if ((s16)actor->worldHeightBits > cameraTrackingWorkspace.projectionHeight) cameraTrackingWorkspace.projectionHeight = actor->worldHeightBits;
        Map_ProjectWorldPositionVector(cameraTrackingWorkspace.targetViewPosition, cameraTrackingWorkspace.actorWorldPosition);
        cameraTrackingWorkspace.targetViewX -= 0x80;
        cameraTrackingWorkspace.targetViewY -= 0x78;
        if (cameraInterpolationInitialized == 0) {
            if (cameraTrackingWorkspace.targetViewX != cameraTrackingWorkspace.currentViewX || cameraTrackingWorkspace.targetViewY != cameraTrackingWorkspace.currentViewY) {
                cameraTrackingWorkspace.initialTargetViewPositionFx12.z = 0;
                cameraTrackingWorkspace.initialViewPositionFx12.z = 0;
                cameraTrackingWorkspace.initialTargetViewPositionFx12.x = cameraTrackingWorkspace.targetViewX * 0x1000;
                cameraTrackingWorkspace.initialTargetViewPositionFx12.y = cameraTrackingWorkspace.targetViewY * 0x1000;
                cameraTrackingWorkspace.initialViewPositionFx12.x = cameraTrackingWorkspace.currentViewX * 0x1000;
                cameraTrackingWorkspace.initialViewPositionFx12.y = cameraTrackingWorkspace.currentViewY * 0x1000;
                cameraInterpolationInitialized = 1;
                Quaternion_InitializeLookAtInterpolation(cameraTrackingWorkspace.lookAtMovementState, &cameraTrackingWorkspace.initialTargetViewPositionFx12, &cameraTrackingWorkspace.initialViewPositionFx12, 0x14, 0x400);
            }
        } else {
            cameraTrackingWorkspace.lookAtMovementState[4] = cameraTrackingWorkspace.targetViewX * 0x1000;
            cameraTrackingWorkspace.lookAtMovementState[5] = cameraTrackingWorkspace.targetViewY * 0x1000;
            cameraTrackingWorkspace.lookAtMovementState[6] = 0;
            cameraTrackingWorkspace.lookAtMovementState[9] = 0;
            VEC_Subtract(&cameraTrackingWorkspace.lookAtMovementState[4], &cameraTrackingWorkspace.lookAtMovementState[7], cameraTrackingWorkspace.cameraDeltaFx12);
            if (movementStepComplete == 0) cameraTrackingWorkspace.lookAtMovementState[11] = VEC_Mag(cameraTrackingWorkspace.cameraDeltaFx12) / 16;
            else cameraTrackingWorkspace.lookAtMovementState[11] = VEC_Mag(cameraTrackingWorkspace.cameraDeltaFx12) / 8;
            if (cameraTrackingWorkspace.lookAtMovementState[11] >= 0x4000) cameraTrackingWorkspace.lookAtMovementState[11] = 0x4000;
            cameraTargetReached = Quaternion_StepLookAtMovementFx32(cameraTrackingWorkspace.lookAtMovementState, 0x2000);
            cameraTrackingWorkspace.currentViewX = cameraTrackingWorkspace.lookAtMovementState[7] >> 12;
            cameraTrackingWorkspace.currentViewY = cameraTrackingWorkspace.lookAtMovementState[8] >> 12;
            if ((cameraTrackingWorkspace.lookAtMovementState[7] & 0xfff) >= 0x800) cameraTrackingWorkspace.currentViewX++;
            if ((cameraTrackingWorkspace.lookAtMovementState[8] & 0xfff) >= 0x800) cameraTrackingWorkspace.currentViewY++;
            Map_SetViewPosition(cameraTrackingWorkspace.currentViewX, cameraTrackingWorkspace.currentViewY);
        }
        if (movementStepComplete != 0 && cameraTargetReached != 0) break;
        waitContext->waitCallback(1);
    }
    actor->movementPending = 0;
}
