#include "types.h"

typedef struct UnitActorCameraTrackingWaitPrefix {
    u8 p0[0xc];
    void (*waitCallback)(s32 a);
} UnitActorCameraTrackingWaitPrefix;

typedef struct UnitActorCameraTrackingActorView {
    u8 p0[0x30];
    u16 worldX, worldHeight, worldZ;
    u8 p36[0x4a];
    u16 movementCommandIndex, movementStepIncrement, h84;
    u8 alternateStepFramePhase : 1;
    u8 b : 1;
    u8 movementCommandState;
    u32 movementCommandAddress;
    u8 p8c[0x4e];
    u16 hda_0 : 1;
    u16 movementPending : 1;
} UnitActorCameraTrackingActorView;

typedef struct UnitActorCameraTrackingVectorFx12 { s32 x, y, z; } UnitActorCameraTrackingVectorFx12;

typedef struct UnitActorCameraTrackingWorkspace {
    u8 actorTileY, actorTileX;
    s16 currentViewY, currentViewX, actorWorldX, projectionHeight, actorWorldZ, targetViewX, targetViewY;
    u8 pad14[4];
    s32 cameraDeltaFx12[3];
    UnitActorCameraTrackingVectorFx12 initialViewPositionFx12;
    UnitActorCameraTrackingVectorFx12 initialTargetViewPositionFx12;
    s32 lookAtMovementState[12];
} UnitActorCameraTrackingWorkspace;

extern void Map_GetViewPosition(s16 *viewXOut, s16 *viewYOut);
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_GetUnit(UnitActorCameraTrackingActorView *actor);
extern void UnitActor_QueueStateAnimationByUnit(u8 *actorManager, s32 unit, s32 c);
extern void UnitActor_GetTilePosition(UnitActorCameraTrackingActorView *actor, u8 *tileXOut, u8 *tileYOut);
extern s32 Dir_FromDelta(s32 deltaX, s32 deltaY);
extern void UnitActor_QueueTurnByUnit(s32 unit, s32 targetDirection, s32 turnStepDelay);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *actorManager, s32 unit);
extern s32 UnitActorManager_StepActorMovement(s32 actorManager, UnitActorCameraTrackingActorView *actor);
extern s32 Map_GetSurfaceHeightAtWorldPosition(s32 worldX, s32 worldZ);
extern void Map_ProjectWorldPositionVector(s16 *projectedPositionOut, s16 *worldPositionInput);
extern void Quaternion_InitializeLookAtInterpolation(s32 *lookAtState, UnitActorCameraTrackingVectorFx12 *targetPositionFx12, UnitActorCameraTrackingVectorFx12 *currentPositionFx12, s32 orientationInterpolationFactorFx12, s32 movementStepDistanceFx12);
extern void VEC_Subtract(s32 *leftVector, s32 *rightVector, s32 *differenceOut);
extern s32 VEC_Mag(s32 *vector);
extern s32 Quaternion_StepLookAtMovementFx32(s32 *lookAtState, s32 arrivalDistanceFx12);
extern void Map_SetViewPosition(s32 viewX, s32 viewY);

void UnitActor_RunMovementWithCameraTracking(s32 actorManager, UnitActorCameraTrackingActorView *actor, u8 *movementCommands, s32 movementStepIncrement, UnitActorCameraTrackingWaitPrefix *waitContext)
{
    UnitActorCameraTrackingWorkspace cameraTrackingWorkspace;
    s32 cameraInterpolationInitialized, cameraTargetReached, movementStepComplete, initialFacingDirection;
    u8 *battleContext;
    u16 actorWorldXHalfword, t1;

    actor->movementStepIncrement = movementStepIncrement;
    actor->movementCommandIndex = 0;
    actor->h84 = 0;
    actor->movementPending = 1;
    actor->alternateStepFramePhase = 0;
    Map_GetViewPosition(&cameraTrackingWorkspace.currentViewX, &cameraTrackingWorkspace.currentViewY);
    battleContext = Battle_GetContext();
    UnitActor_QueueStateAnimationByUnit(battleContext + 0x1b8 + 0x9c00, UnitActor_GetUnit(actor), 1);
    UnitActor_GetTilePosition(actor, &cameraTrackingWorkspace.actorTileX, &cameraTrackingWorkspace.actorTileY);
    initialFacingDirection = Dir_FromDelta((s8)(movementCommands[2] - cameraTrackingWorkspace.actorTileX), (s8)(movementCommands[3] - cameraTrackingWorkspace.actorTileY));
    UnitActor_QueueTurnByUnit(UnitActor_GetUnit(actor), initialFacingDirection, 4);
    for (;;) {
        battleContext = Battle_GetContext();
        if (UnitActor_IsQueueEmptyByUnit(battleContext + 0x1b8 + 0x9c00, UnitActor_GetUnit(actor)) != 0) break;
        waitContext->waitCallback(1);
    }
    cameraInterpolationInitialized = 0;
    for (;;) {
        actor->movementCommandAddress = (u32)movementCommands;
        movementStepComplete = UnitActorManager_StepActorMovement(actorManager, actor);
        actor->movementCommandAddress = 0;
        actorWorldXHalfword = actor->worldX;
        cameraTrackingWorkspace.projectionHeight = actor->worldHeight;
        cameraTrackingWorkspace.actorWorldX = actorWorldXHalfword;
        cameraTrackingWorkspace.actorWorldZ = actor->worldZ;
        cameraTrackingWorkspace.projectionHeight = Map_GetSurfaceHeightAtWorldPosition(cameraTrackingWorkspace.actorWorldX, cameraTrackingWorkspace.actorWorldZ);
        if ((s16)actor->worldHeight > cameraTrackingWorkspace.projectionHeight) cameraTrackingWorkspace.projectionHeight = actor->worldHeight;
        Map_ProjectWorldPositionVector(&cameraTrackingWorkspace.targetViewX, &cameraTrackingWorkspace.actorWorldX);
        cameraTrackingWorkspace.targetViewX -= 0x80;
        cameraTrackingWorkspace.targetViewY -= 0x78;
        if (cameraInterpolationInitialized == 0) {
            if (cameraTrackingWorkspace.targetViewX != cameraTrackingWorkspace.currentViewX || cameraTrackingWorkspace.targetViewY != cameraTrackingWorkspace.currentViewY) {
                cameraTrackingWorkspace.initialTargetViewPositionFx12.z = 0;
                cameraTrackingWorkspace.initialViewPositionFx12.z = 0;
                cameraTrackingWorkspace.initialTargetViewPositionFx12.x = cameraTrackingWorkspace.targetViewX << 12;
                cameraTrackingWorkspace.initialTargetViewPositionFx12.y = cameraTrackingWorkspace.targetViewY << 12;
                cameraTrackingWorkspace.initialViewPositionFx12.x = cameraTrackingWorkspace.currentViewX << 12;
                cameraTrackingWorkspace.initialViewPositionFx12.y = cameraTrackingWorkspace.currentViewY << 12;
                cameraInterpolationInitialized = 1;
                Quaternion_InitializeLookAtInterpolation(cameraTrackingWorkspace.lookAtMovementState, &cameraTrackingWorkspace.initialTargetViewPositionFx12, &cameraTrackingWorkspace.initialViewPositionFx12, 0x14, 0x400);
            }
        } else {
            cameraTrackingWorkspace.lookAtMovementState[4] = cameraTrackingWorkspace.targetViewX << 12;
            cameraTrackingWorkspace.lookAtMovementState[5] = cameraTrackingWorkspace.targetViewY << 12;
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
