#include "types.h"

typedef struct { u8 rgba[4]; } EfxAuxPlaybackRgbaBytes;
typedef struct { u32 x, y, z, d; } EfxAuxPlaybackVectorCarrier;

typedef struct {
    u8 *entryColorCurves;
    s8 *playbackIndicesByColorEntry;
    u8 *playbackRotationCurves;
    u8 *playbackScaleCurves;
    u8 *playbackDepthSortCurves;
    u8 *playbackColorCurves;
    u8 pad18[0x24 - 0x18];
    u8 colorEntryCount;
    u8 playbackEntryCount;
    u8 pad26[2];
    u32 evaluationIndex;
    EfxAuxPlaybackRgbaBytes *modulatedColors;
    EfxAuxPlaybackVectorCarrier *playbackRotations;
    EfxAuxPlaybackVectorCarrier *playbackScales;
    u32 *playbackDepthSortOffsets;
    u8 *playbackTransformMatrices;
    u8 pad40a[0x40 - 0x40];
    u8 playbackBuffersSuspended : 1;
} EfxAuxPlaybackCurveStateView;

extern u32 Curve_EvaluateColorChannels(void *, u32);
extern EfxAuxPlaybackVectorCarrier Curve_EvaluateVector(void *, u32);
extern u32 Curve_EvaluateLinearIntegerChannel(void *, u32);
extern void Mtx_BuildFromRotation(void *, void *, u32);
extern void MTX_ScaleApply44(void *, void *, u32, u32, u32);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void EfxAux_UpdatePlaybackCurves(void *playbackListHead, EfxAuxPlaybackCurveStateView *playbackState)
{
    s32 i;
    s32 playbackIndex;
    EfxAuxPlaybackRgbaBytes entryColorSample;
    EfxAuxPlaybackRgbaBytes entryColorSampleCopy;
    EfxAuxPlaybackRgbaBytes playbackColorSampleCopy;
    EfxAuxPlaybackVectorCarrier rotationSample;
    EfxAuxPlaybackVectorCarrier scaleSample;

    if (playbackListHead == 0 || playbackState == 0) return;
    if (playbackState->playbackBuffersSuspended == 1) return;
    i = 0;
    goto c1;
b1:
    playbackIndex = playbackState->playbackIndicesByColorEntry[i];
    if (playbackIndex != -1) {
        u32 packedColorSample, modulatedComponent;
        packedColorSample = Curve_EvaluateColorChannels(playbackState->entryColorCurves + i * 0x44, playbackState->evaluationIndex);
        *(u32 *)&entryColorSampleCopy = packedColorSample;
        *(u32 *)&entryColorSample = packedColorSample;
        packedColorSample = Curve_EvaluateColorChannels(playbackState->playbackColorCurves + playbackIndex * 0x44, playbackState->evaluationIndex);
        *(u32 *)&playbackState->modulatedColors[i] = packedColorSample;
        *(u32 *)&playbackColorSampleCopy = packedColorSample;
        modulatedComponent = (u8)((entryColorSample.rgba[0] * playbackState->modulatedColors[i].rgba[0]) >> 4);
        if (modulatedComponent > 0x1f) playbackState->modulatedColors[i].rgba[0] = 0x1f; else playbackState->modulatedColors[i].rgba[0] = modulatedComponent;
        modulatedComponent = (u8)((entryColorSample.rgba[1] * playbackState->modulatedColors[i].rgba[1]) >> 4);
        if (modulatedComponent > 0x1f) playbackState->modulatedColors[i].rgba[1] = 0x1f; else playbackState->modulatedColors[i].rgba[1] = modulatedComponent;
        modulatedComponent = (u8)((entryColorSample.rgba[2] * playbackState->modulatedColors[i].rgba[2]) >> 4);
        if (modulatedComponent > 0x1f) playbackState->modulatedColors[i].rgba[2] = 0x1f; else playbackState->modulatedColors[i].rgba[2] = modulatedComponent;
        modulatedComponent = (u8)((entryColorSample.rgba[3] * playbackState->modulatedColors[i].rgba[3]) >> 4);
        if (modulatedComponent > 0x1f) playbackState->modulatedColors[i].rgba[3] = 0x1f; else playbackState->modulatedColors[i].rgba[3] = modulatedComponent;
    }
    i++;
c1:
    if (i < playbackState->colorEntryCount) goto b1;
    i = 0;
    goto c2;
b2:
    rotationSample = Curve_EvaluateVector(playbackState->playbackRotationCurves + i * 0x34, playbackState->evaluationIndex);
    playbackState->playbackRotations[i] = rotationSample;
    scaleSample = Curve_EvaluateVector(playbackState->playbackScaleCurves + i * 0x34, playbackState->evaluationIndex);
    playbackState->playbackScales[i] = scaleSample;
    playbackState->playbackDepthSortOffsets[i] = Curve_EvaluateLinearIntegerChannel(playbackState->playbackDepthSortCurves + i * 16, playbackState->evaluationIndex);
    Mtx_BuildFromRotation(playbackState->playbackRotations + i, playbackState->playbackTransformMatrices + i * 64, 4);
    {
        EfxAuxPlaybackVectorCarrier *scaleVector = playbackState->playbackScales + i;
        MTX_ScaleApply44(playbackState->playbackTransformMatrices + i * 64, playbackState->playbackTransformMatrices + i * 64, scaleVector->x, scaleVector->y, scaleVector->z);
    }
    i++;
c2:
    if (i < playbackState->playbackEntryCount) goto b2;
    playbackState->evaluationIndex += 2;
}
