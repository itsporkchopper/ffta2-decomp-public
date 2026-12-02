#include "types.h"

#include "efx_element.h"
#include "dual_screen_3d_state.h"
typedef struct { u8 r, g, b, a; } Col;

extern void Vec3_AddTo(void *, void *);
extern void Vec3_MultiplyComponentsFx32InPlace(void *, void *);
extern void Mtx_SetCurrent(void *source);
extern void Mtx_TransformPoint(void *, void *);
extern u32 Curve_EvaluateColorChannels(void *, s32);
extern void Color_MultiplyRgbaBytes(void *, void *, void *);
extern s32 Curve_EvaluateLinearIntegerChannel(void *, s32);
extern void G3X_SetClearColor(u32 color, u32 alpha, u16 depth, u32 polygonId, u32 fogEnabled);

void EfxElement_UpdateDualScreen3DState(EfxDualScreen3DElement *element)
{
    EfxDualScreen3DElementResource *elementResource = (EfxDualScreen3DElementResource *)element->base.elementResource;
    DualScreen3DVector translation, rotationAngles, scaleFactors;
    EfxElementVec4 positionSample, rotationSample, scaleSample;
    u32 clearColorRgba;
    volatile u32 colorEvaluationSnapshot, clearColorEvaluationSnapshot;
    u32 evaluatedColorRgba, evaluatedClearColorRgba;
    positionSample = Curve_EvaluateVector(&elementResource->translation, element->base.evaluationIndex);
    element->translation = positionSample;
    Vec3_AddTo(&element->translation, &element->base.localPosition);
    if (element->base.transformMatrix != 0) {
        Mtx_SetCurrent(element->base.transformMatrix);
        Mtx_TransformPoint(&element->translation, &element->translation);
    }
    element->base.previousPosition = element->base.currentPosition;
    element->base.currentPosition = element->translation;
    rotationSample = Curve_EvaluateVector(&elementResource->rotation, element->base.evaluationIndex);
    element->base.rotation = rotationSample;
    if (elementResource->base.addBaseRotation) Vec3_AddTo(&element->base.rotation, &element->base.baseRotation);
    scaleSample = Curve_EvaluateVector(&elementResource->scale, element->base.evaluationIndex);
    element->base.scale = scaleSample;
    if (elementResource->base.multiplyBaseScale) Vec3_MultiplyComponentsFx32InPlace(&element->base.scale, &element->base.baseScale);
    evaluatedColorRgba = Curve_EvaluateColorChannels(&elementResource->color, element->base.evaluationIndex);
    element->base.drawColor.rgba = evaluatedColorRgba;
    colorEvaluationSnapshot = evaluatedColorRgba;
    if (element->base.colorModulation.rgba != 0x10101010) {
        Color_MultiplyRgbaBytes(&element->base.drawColor, &element->base.drawColor, &element->base.colorModulation);
    }
    element->depthSortOffset = Curve_EvaluateLinearIntegerChannel(&elementResource->depthSortOffset, element->base.evaluationIndex);
    element->captureBlendCoefficientA = Curve_EvaluateLinearIntegerChannel(&elementResource->captureBlendCoefficientA, element->base.evaluationIndex);
    element->captureBlendCoefficientB = Curve_EvaluateLinearIntegerChannel(&elementResource->captureBlendCoefficientB, element->base.evaluationIndex);
    if (!elementResource->drawAsTransformedQuad) {
        evaluatedClearColorRgba = Curve_EvaluateColorChannels(&elementResource->clearColor, element->base.evaluationIndex);
        clearColorRgba = evaluatedClearColorRgba;
        clearColorEvaluationSnapshot = evaluatedClearColorRgba;
        G3X_SetClearColor((u16)(((u8 *)&clearColorRgba)[0] | (((u8 *)&clearColorRgba)[1] << 5) | (((u8 *)&clearColorRgba)[2] << 10)), 0x1f, 0x7fff, 0x3f, 0);
        translation.x = element->translation.x; translation.y = element->translation.y; translation.z = element->translation.z;
        rotationAngles.x = element->base.rotation.x; rotationAngles.y = element->base.rotation.y; rotationAngles.z = element->base.rotation.z;
        scaleFactors.x = element->base.scale.x; scaleFactors.y = element->base.scale.y; scaleFactors.z = element->base.scale.z;
        DualScreen3D_SetTransform(translation, rotationAngles, scaleFactors);
        DualScreen3D_SetSortDepthOffset(element->depthSortOffset);
        DualScreen3D_SetColorAndAlpha(element->base.drawColor.channels[0], element->base.drawColor.channels[1], element->base.drawColor.channels[2], element->base.drawColor.channels[3]);
        DualScreen3D_SetCaptureBlendCoefficients(element->captureBlendCoefficientA & 0xff, element->captureBlendCoefficientB & 0xff);
    }
    EfxNode_ProcessActivationSlots(2, &element->base);
}
