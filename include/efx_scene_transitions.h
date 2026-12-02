#ifndef EFX_SCENE_TRANSITIONS_H
#define EFX_SCENE_TRANSITIONS_H

#include "unit_actor.h"

typedef struct {
    u8 actorAlphaTransitionPhase;
    u8 reserved01[3];
    u32 excludedUnits[12];
    s8 sceneActorAlphaFactor;
    u8 reserved35[3];
} EfxActorAlphaTransition;

typedef struct {
    s32 stepFx12;
    s32 valueFx12;
} EfxTransitionComponent;

typedef struct {
    EfxTransitionComponent red;
    EfxTransitionComponent green;
    EfxTransitionComponent blue;
    EfxTransitionComponent alpha;
} EfxActorColorTransition;

typedef struct {
    s32 redFx12;
    s32 greenFx12;
    s32 blueFx12;
} EfxPaletteRgbFx12;

typedef struct {
    u32 paletteByteCount;
    EfxPaletteRgbFx12 *steps;
    EfxPaletteRgbFx12 *values;
    u16 *paletteColors;
    u8 paletteTransferPhase;
    u8 resetTail[3];
} EfxActorPaletteTransition;

typedef struct {
    EfxTransitionComponent layer0;
    EfxTransitionComponent layer2;
    EfxTransitionComponent layer1;
} EfxLayerColorTransitions;

typedef union {
    struct {
        EfxLayerColorTransitions red;
        u8 redResetTail[8];
        EfxLayerColorTransitions green;
        u8 greenResetTail[8];
        EfxLayerColorTransitions blue;
        u8 blueResetTail[0x18];
        EfxTransitionComponent layer1Alpha;
    } components;
    s32 words[30];
} EfxLayerTransitions;

typedef struct {
    s16 remainingTransitionAmount;
    u8 paletteTransitionActive : 1;
    u8 actorPaletteTransfersEnabled : 1;
    u8 reserved03;
    EfxActorColorTransition actorColors[UNIT_ACTOR_POOL_COUNT];
    EfxActorPaletteTransition actorPalettes[UNIT_ACTOR_POOL_COUNT];
    EfxLayerTransitions layers;
} EfxScenePaletteTransition;

extern EfxActorAlphaTransition gEfxSceneActorAlphaTransitionPhaseStorage;
extern EfxScenePaletteTransition gEfxScenePaletteTransitionControlStorage;

#endif
