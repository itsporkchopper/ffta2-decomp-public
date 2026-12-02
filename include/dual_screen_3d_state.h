#ifndef DUAL_SCREEN_3D_STATE_H
#define DUAL_SCREEN_3D_STATE_H

#include "types.h"
#include "assert_size.h"

typedef struct {
    u16 effectResourceId;
    u16 reserved02;
    u32 effectRenderingEnabled;
    u32 effectHandle;
    u32 audioPlayer;
    u32 hBlankLayerSplitMode;
    u32 swapCount;
    u32 dualScreenEnabled;
} DualScreen3DControl;

typedef s32 (*DualScreen3DSequenceCallback)(u32 argument, u32 previousBattleSlot, u32 nextBattleSlot, u32 sequenceStep);

typedef struct {
    u32 callbackTickCount;
    u32 callbackStepCount;
    u8 *sequenceBattleSlots;
    s32 sequenceBattleSlotCount;
    DualScreen3DSequenceCallback callback;
    u32 callbackArgument;
} DualScreen3DSequenceState;

typedef struct {
    s32 x, y, z;
} DualScreen3DVector;
SYSTEM_DATA_ASSERT_SIZE(DualScreen3DVector, 0xc);

typedef struct {
    s32 transform[4][4];
    u16 color;
    u8 alpha;
    u8 reserved43;
    u32 sortDepthOffset;
    u8 captureBlendCoefficientA;
    u8 captureBlendCoefficientB;
    u8 reserved4a[6];
} DualScreen3DRenderState;
SYSTEM_DATA_ASSERT_SIZE(DualScreen3DRenderState, 0x50);

/* Three separate .bss objects, laid out back to back. */
extern DualScreen3DControl gDualScreen3D;
extern DualScreen3DSequenceState gDualScreen3DSequenceRequestState;
extern DualScreen3DRenderState gDualScreen3DRenderState;

void DualScreen3D_InitRenderState(void);
DualScreen3DRenderState *DualScreen3D_GetRenderState(void);
void DualScreen3D_SetTransform(DualScreen3DVector translation, DualScreen3DVector rotation, DualScreen3DVector scale);
void DualScreen3D_SetSortDepthOffset(u32 sortDepthOffset);
void DualScreen3D_SetColorAndAlpha(u32 red, u32 green, u32 blue, u32 alpha);
void DualScreen3D_SetCaptureBlendCoefficients(u32 coefficientA, u32 coefficientB);
void DualScreen3D_SetHBlankLayerSplitMode(u32 hBlankLayerSplitMode);
void DualScreen3D_SetEffectResourceId(u16 effectResourceId);
u32 DualScreen3D_GetEffectStatus(void);

#endif
