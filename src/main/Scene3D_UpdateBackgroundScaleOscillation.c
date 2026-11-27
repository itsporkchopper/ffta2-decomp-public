#include "types.h"

typedef struct {
    u8 pad[0x38];
    s16 oscillationScaleXEndpointAFx12, oscillationScaleXEndpointBFx12, oscillationScaleYEndpointAFx12, oscillationScaleYEndpointBFx12;
    u16 scaleXPhasePeriod, scaleXPhaseCounter, scaleYPhasePeriod, scaleYPhaseCounter, oscillatingScaleXFx12, oscillatingScaleYFx12;
} Scene3DScaleOscillationMotionView;
typedef struct { u8 pad[0x28]; Scene3DScaleOscillationMotionView *motionState; } Scene3DScaleOscillationElementPrefixView;

extern const s16 gFxSinCosFirstQuadrantView[];
extern s32 _s32_div_f(s32, s32);

void Scene3D_UpdateBackgroundScaleOscillation(Scene3DScaleOscillationElementPrefixView *element)
{
    Scene3DScaleOscillationMotionView *motionState = element->motionState;
    u16 phaseAngleIndex;
    s16 biasedSineFx12, interpolationWeightFx12;
    s32 endpointDeltaFx12, endpointBFx12;

    phaseAngleIndex = _s32_div_f(motionState->scaleXPhaseCounter * 0xffff, motionState->scaleXPhasePeriod);
    biasedSineFx12 = gFxSinCosFirstQuadrantView[(phaseAngleIndex >> 4) * 2];
    endpointBFx12 = motionState->oscillationScaleXEndpointBFx12;
    endpointDeltaFx12 = motionState->oscillationScaleXEndpointAFx12;
    biasedSineFx12 = (biasedSineFx12 + 0x1000);
    endpointDeltaFx12 = endpointDeltaFx12 - endpointBFx12;
    interpolationWeightFx12 = biasedSineFx12 / 2;
    motionState->oscillatingScaleXFx12 = endpointBFx12 + (endpointDeltaFx12 * interpolationWeightFx12) / 4096;

    phaseAngleIndex = _s32_div_f(motionState->scaleYPhaseCounter * 0xffff, motionState->scaleYPhasePeriod);
    biasedSineFx12 = gFxSinCosFirstQuadrantView[(phaseAngleIndex >> 4) * 2];
    endpointBFx12 = motionState->oscillationScaleYEndpointBFx12;
    endpointDeltaFx12 = motionState->oscillationScaleYEndpointAFx12;
    biasedSineFx12 = (biasedSineFx12 + 0x1000);
    endpointDeltaFx12 = endpointDeltaFx12 - endpointBFx12;
    interpolationWeightFx12 = biasedSineFx12 / 2;
    motionState->oscillatingScaleYFx12 = endpointBFx12 + (endpointDeltaFx12 * interpolationWeightFx12) / 4096;

    motionState->scaleXPhaseCounter = motionState->scaleXPhaseCounter + 1;
    if (motionState->scaleXPhaseCounter == motionState->scaleXPhasePeriod) {
        motionState->scaleXPhaseCounter = 0;
    }
    motionState->scaleYPhaseCounter = motionState->scaleYPhaseCounter + 1;
    if (motionState->scaleYPhaseCounter == motionState->scaleYPhasePeriod) {
        motionState->scaleYPhaseCounter = 0;
    }
}
