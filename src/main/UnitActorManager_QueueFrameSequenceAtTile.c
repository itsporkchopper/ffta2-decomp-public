#include "map_projection.h"
#include "unit_actor.h"

extern u32 EventScript_GetSceneMode(void);
extern void Sound_PlayBattleEffect(u32 soundId);
extern UnitActorFrameSequenceEntry *List_Prepend(UnitActorFrameSequenceEntry *head, UnitActorFrameSequenceEntry *entry);

void UnitActorManager_QueueFrameSequenceAtTile(UnitActorFrameSequenceState *state, s32 tileX, u8 tileY, u32 useAlternateFrames, u32 enteringSurface)
{
    UnitActorFrameSequenceEntry *frameSequence;
    s16 worldPosition[3];
    if (EventScript_GetSceneMode() == 2) return;
    if (state->unitActionOrTransitionFlag) return;
    if (enteringSurface) Sound_PlayBattleEffect(0x2d); else Sound_PlayBattleEffect(0x2e);
    frameSequence = UnitActorManager_FindUnusedFrameSequenceSlot(state->entries);
    if (frameSequence == 0) return;
    Map_GetTileSurfaceWorldPosition(&worldPosition[0], &worldPosition[1], &worldPosition[2], tileX, tileY);
    Map_ProjectWorldPositionVector(frameSequence->projectedPosition.components, worldPosition);
    frameSequence->projectedPosition.z += Map_GetWorldPositionDepthOffsetThunk(worldPosition) + 6;
    frameSequence->drawFrameIndex = 0;
    frameSequence->nextFrameIndex = 0;
    frameSequence->framesRemaining = 0;
    frameSequence->flags = UNIT_ACTOR_FRAME_SEQUENCE_ACTIVE;
    if (useAlternateFrames) frameSequence->flags |= UNIT_ACTOR_FRAME_SEQUENCE_ALTERNATE;
    state->head = List_Prepend(state->head, frameSequence);
}
