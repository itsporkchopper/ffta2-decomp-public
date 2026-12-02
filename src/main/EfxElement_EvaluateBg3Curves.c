#include "types.h"

#include "efx_element.h"
extern void Vec3_AddTo(void *destination, void *addend);
extern void Vec3_MultiplyComponentsFx32InPlace(void *vector, void *componentFactorsFx12);
extern void Mtx_SetCurrent(void *matrix);
extern void Mtx_TransformPoint(void *sourcePoint, void *pointOut);
extern s32 Curve_EvaluateLinearIntegerChannel(void *channel, s32 evaluationIndex);
extern s32 Curve_EvaluateColorChannels(void *colorChannels, s32 evaluationIndex);
extern void Color_MultiplyRgbaBytes(void *colorOut, void *leftColor, void *rightColor);
extern void EfxElement_ModulateAndQueueBgPalette(void *bg3Resource, EfxElementRgba *rgbModulation);

void EfxElement_EvaluateBg3Curves(EfxBg3Element *element)
{
    EfxElementVec4 positionSample;
    EfxElementVec4 rotationSample;
    EfxElementVec4 scaleSample;
    volatile s32 colorEvaluationSnapshot;
    EfxBg3ElementResource *elementResource = (EfxBg3ElementResource *)element->base.elementResource;
    s32 r;

    positionSample = Curve_EvaluateVector(&elementResource->position, element->base.evaluationIndex);
    element->drawPosition = positionSample;
    Vec3_AddTo(&element->drawPosition, &element->base.localPosition);
    if (element->base.transformMatrix != 0) {
        Mtx_SetCurrent(element->base.transformMatrix);
        Mtx_TransformPoint(&element->drawPosition, &element->drawPosition);
    }
    element->base.previousPosition = element->base.currentPosition;
    element->base.currentPosition = element->drawPosition;
    rotationSample = Curve_EvaluateVector(&elementResource->rotation, element->base.evaluationIndex);
    element->base.rotation = rotationSample;
    if (elementResource->base.addBaseRotation) Vec3_AddTo(&element->base.rotation, &element->base.baseRotation);
    scaleSample = Curve_EvaluateVector(&elementResource->scale, element->base.evaluationIndex);
    element->base.scale = scaleSample;
    if (elementResource->base.multiplyBaseScale) Vec3_MultiplyComponentsFx32InPlace(&element->base.scale, &element->base.baseScale);
    r = Curve_EvaluateLinearIntegerChannel(&elementResource->blendCoefficientA, element->base.evaluationIndex);
    element->blendCoefficientA = r;
    if (r < 0) {
        element->blendCoefficientA = 0;
    } else if (r > 0x10) {
        element->blendCoefficientA = 0x10;
    }
    r = Curve_EvaluateLinearIntegerChannel(&elementResource->blendCoefficientB, element->base.evaluationIndex);
    element->blendCoefficientB = r;
    if (r < 0) {
        element->blendCoefficientB = 0;
    } else if (r > 0x10) {
        element->blendCoefficientB = 0x10;
    }
    {
        u8 *bg3Resource = elementResource->bg3Resource;
        if (bg3Resource != 0 && *(u16 *)(bg3Resource + 0x18) == 8) {
            r = Curve_EvaluateColorChannels(&elementResource->color, element->base.evaluationIndex);
            element->base.drawColor.rgba = r;
            colorEvaluationSnapshot = r;
            if (element->base.colorModulation.rgba != 0x10101010) {
                Color_MultiplyRgbaBytes(&element->base.drawColor, &element->base.drawColor, &element->base.colorModulation);
            }
            EfxElement_ModulateAndQueueBgPalette(elementResource->bg3Resource, &element->base.drawColor);
        }
    }
    EfxNode_ProcessActivationSlots(2, &element->base);
}
