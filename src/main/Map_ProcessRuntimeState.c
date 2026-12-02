#include "map_texture_animation.h"
typedef struct { u8 pad[8]; u8 animationCount; } MapRuntimeAnimationSectionPrefixView;
typedef struct {
    u16 loadState;
    u8 p2[0xa];
    struct { s32 b0 : 1, contextReleaseRequested : 1, b2 : 1, b3 : 1, textureAnimationUpdatesEnabled : 1, hasEnvironmentSelection : 1, b6 : 1, b7 : 1, rest : 24; } stateFlags;
    u8 p10[2];
    u16 updateFrameCounter;
    u8 p14[0x68 - 0x14];
    u8 viewMoveState[0x40];
    u8 viewScaleInterpolationPrefix[0x1c];
    struct { s32 b0 : 1, viewScaleStepDeferred : 1, b2 : 1, viewScaleInterpolationActive : 1, rest : 28; } viewScaleFlags;
    u8 pc8[0xf0 - 0xc8];
    void *quadSection;
    u8 pf4[0x100 - 0xf4];
    MapRuntimeAnimationSectionPrefixView *textureAnimationSection;
    u8 p104[8];
    MapTextureAnimation *textureAnimationStates;
    u8 p110[0x184 - 0x110];
    void *environmentTextureElements;
    u8 p188[8];
    void *weatherCommandData;
    void *backdropCommandData;
    u8 p198[0x1bc - 0x198];
    void *mapDataBuffer;
} MapRuntimeUpdateContextPrefixView;
extern MapRuntimeUpdateContextPrefixView *gMapControl;
extern s32 Map_StepResourceLoadState(void);
extern s32 Map_IsViewMoving(void);
extern void MapView_UpdateMove(void *, s16 *, s16 *);
extern void MapView_SetPosition(void *, s32, s32);
extern s32 Map_StepViewScaleInterpolation(void *);
extern void Mem_Free(void *);
extern void Scene3D_ReleaseEnvironmentResources(void);
extern void Scene3D_UpdateWeatherAndBackdropState(void);
extern void Map_ResetViewAndRenderState(void);
extern void Map_ReleaseContext(void);

static inline void fr(void *allocation) { if (allocation) Mem_Free(allocation); }

void Map_ProcessRuntimeState(void)
{
    if (gMapControl == 0) return;
    if (gMapControl->loadState < 0x10) {
        while (Map_StepResourceLoadState() == 0) {}
    }
    switch (gMapControl->loadState) {
    case 0x10: {
        s16 viewCoordinatesYX[2];
        if (Map_IsViewMoving() != 0) {
            MapView_UpdateMove(gMapControl->viewMoveState, &viewCoordinatesYX[1], &viewCoordinatesYX[0]);
            MapView_SetPosition(gMapControl, viewCoordinatesYX[1], viewCoordinatesYX[0]);
        }
        if (gMapControl->stateFlags.textureAnimationUpdatesEnabled != 0 && gMapControl->textureAnimationSection != 0) {
            u8 animationIndex = 0;
            goto cond;
        body:
            Map_StepTextureAnimation(&gMapControl->textureAnimationStates[animationIndex], gMapControl->quadSection);
            animationIndex++;
        cond:
            if (animationIndex < gMapControl->textureAnimationSection->animationCount) goto body;
        }
        if (gMapControl->viewScaleFlags.viewScaleStepDeferred != 0) {
            gMapControl->viewScaleFlags.viewScaleStepDeferred = 0;
        } else if (gMapControl->viewScaleFlags.viewScaleInterpolationActive != 0) {
            if (Map_StepViewScaleInterpolation(gMapControl->viewScaleInterpolationPrefix) != 0) gMapControl->viewScaleFlags.viewScaleInterpolationActive = 0;
        }
        gMapControl->updateFrameCounter++;
        if (gMapControl->updateFrameCounter >= 0x38) gMapControl->updateFrameCounter = 0;
        break;
    }
    case 0x11:
        if (gMapControl->mapDataBuffer != 0) { fr(gMapControl->mapDataBuffer); gMapControl->mapDataBuffer = 0; }
        if (*(void **)((u8 *)gMapControl + 0x1c) != 0) { fr(*(void **)((u8 *)gMapControl + 0x1c)); *(void **)((u8 *)gMapControl + 0x1c) = 0; }
        if (gMapControl->textureAnimationStates != 0) { fr(gMapControl->textureAnimationStates); gMapControl->textureAnimationStates = 0; }
        if (gMapControl->stateFlags.hasEnvironmentSelection != 0) { Scene3D_ReleaseEnvironmentResources(); gMapControl->stateFlags.hasEnvironmentSelection = 0; }
        if (gMapControl->weatherCommandData != 0) { fr(gMapControl->weatherCommandData); gMapControl->weatherCommandData = 0; }
        if (gMapControl->backdropCommandData != 0) { fr(gMapControl->backdropCommandData); gMapControl->backdropCommandData = 0; }
        if (gMapControl->environmentTextureElements != 0) { fr(gMapControl->environmentTextureElements); gMapControl->environmentTextureElements = 0; }
        Map_ResetViewAndRenderState();
        gMapControl->loadState = 2;
        if (gMapControl->stateFlags.contextReleaseRequested != 0) Map_ReleaseContext();
        break;
    }
    if (gMapControl->stateFlags.hasEnvironmentSelection != 0) Scene3D_UpdateWeatherAndBackdropState();
}
