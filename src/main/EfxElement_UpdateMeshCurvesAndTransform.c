#include "types.h"
typedef struct { u32 w[4]; } EfxMeshCurveVectorCarrier;
typedef struct { u32 matrixElements[16]; } EfxMeshCurveMatrix4x4;
typedef struct {
    u8 pad0[0x48]; u8 rotationOrder;
    u8 f49_a : 2; u8 multiplyBaseScale : 1; u8 addBaseRotation : 1;
    u8 pad49 : 4;
    u8 f4a_a : 2; u8 meshTransformMode : 3; u8 pad4a : 3;
    u8 f4b_a : 1; u8 skipMatrixScaleApplication : 1;
} EfxMeshCurveResourceFlagsView;
typedef struct { u8 pad0[8]; u8 *transformMatrix; u8 pad1[4]; EfxMeshCurveResourceFlagsView *elementResource; } EfxMeshCurveElementPrefix;
typedef struct { s32 evaluatedColorSnapshot; EfxMeshCurveVectorCarrier positionSample; EfxMeshCurveVectorCarrier scaleSample; EfxMeshCurveVectorCarrier rotationSample; EfxMeshCurveMatrix4x4 motionAlignmentMatrix; } EfxMeshCurveEvaluationWorkspace;
extern void Curve_EvaluateVector(void *vectorOut, void *vectorChannel, s32 evaluationIndex);
extern void Vec3_AddTo(void *destination, void *addend);
extern void Vec3_MultiplyComponentsFx32InPlace(void *vector, void *componentFactorsFx12);
extern s32 Curve_EvaluateLinearIntegerChannel(void *channel, s32 evaluationIndex);
extern s32 Curve_EvaluateColorChannels(void *colorChannels, s32 evaluationIndex);
extern void Color_MultiplyRgbaBytes(void *colorOut, void *leftColor, void *rightColor);
extern void Mtx_BuildFromRotation(void *rotationAngles, void *matrixOut, s32 rotationOrder);
extern void Mtx_SetCurrent(void *matrix);
extern void Mtx_TransformPoint(void *sourcePoint, void *pointOut);
extern void MTX_Concat44(void *leftMatrix, void *rightMatrix, void *matrixOut);
extern void MTX_ScaleApply44(void *sourceMatrix, void *matrixOut, s32 scaleXFx12, s32 scaleYFx12, s32 scaleZFx12);
extern void EfxElement_BuildMotionAlignmentMatrix(void *matrixOut, void *element);
extern void EfxElement_BuildMotionAlignmentMatrixFromPositions(void *matrixOut, void *element, void *previousPosition, void *currentPosition);
extern void EfxNode_ProcessActivationSlots(s32 activationMode, void *elementState);

#define F(T, off) (*(T *)((u8 *)element + (off)))
#define S(off) F(s32, off)

void EfxElement_UpdateMeshCurvesAndTransform(EfxMeshCurveElementPrefix *element)
{
    EfxMeshCurveEvaluationWorkspace curveWorkspace;
    EfxMeshCurveResourceFlagsView *elementResource = element->elementResource;
    s32 r;
    s32 colorModulationRgba;
    Curve_EvaluateVector(&curveWorkspace.rotationSample, (u8 *)elementResource + 0x94, S(0x28));
    F(EfxMeshCurveVectorCarrier, 0xf0) = curveWorkspace.rotationSample;
    if (elementResource->addBaseRotation) Vec3_AddTo((u8 *)element + 0xf0, (u8 *)element + 0xc0);
    Curve_EvaluateVector(&curveWorkspace.scaleSample, (u8 *)elementResource + 0xc8, S(0x28));
    F(EfxMeshCurveVectorCarrier, 0x100) = curveWorkspace.scaleSample;
    if (element->elementResource->multiplyBaseScale) Vec3_MultiplyComponentsFx32InPlace((u8 *)element + 0x100, (u8 *)element + 0xe0);
    Curve_EvaluateVector(&curveWorkspace.positionSample, (u8 *)elementResource + 0xfc, S(0x28));
    F(EfxMeshCurveVectorCarrier, 0x1f8) = curveWorkspace.positionSample;
    S(0x24c) = Curve_EvaluateLinearIntegerChannel((u8 *)elementResource + 0x140, S(0x28));
    r = Curve_EvaluateColorChannels((u8 *)elementResource + 0x50, S(0x28));
    S(0x208) = r;
    colorModulationRgba = S(0x1d0);
    curveWorkspace.evaluatedColorSnapshot = r;
    if (colorModulationRgba != 0x10101010) Color_MultiplyRgbaBytes((u8 *)element + 0x208, (u8 *)element + 0x208, (u8 *)element + 0x1d0);
    r = Curve_EvaluateLinearIntegerChannel((u8 *)elementResource + 0x30, S(0x28));
    if (r != 100) F(u8, 0x20b) = F(u8, 0x20b) * r / 100;
    S(0x1d4) = S(0x208);
    Mtx_BuildFromRotation((u8 *)element + 0xf0, (u8 *)element + 0x20c, elementResource->rotationOrder);
    Vec3_AddTo((u8 *)element + 0x1f8, (u8 *)element + 0x40);
    F(EfxMeshCurveVectorCarrier, 0x80) = F(EfxMeshCurveVectorCarrier, 0x70);
    F(EfxMeshCurveVectorCarrier, 0x70) = F(EfxMeshCurveVectorCarrier, 0x1f8);
    if (element->transformMatrix != 0) {
        Mtx_SetCurrent(element->transformMatrix);
        Mtx_TransformPoint((u8 *)element + 0x1f8, (u8 *)element + 0x1f8);
        if (elementResource->meshTransformMode == 0) MTX_Concat44((u8 *)element + 0x20c, element->transformMatrix + 0x40, (u8 *)element + 0x20c);
    }
    F(EfxMeshCurveVectorCarrier, 0x60) = F(EfxMeshCurveVectorCarrier, 0x50);
    F(EfxMeshCurveVectorCarrier, 0x50) = F(EfxMeshCurveVectorCarrier, 0x1f8);
    switch (elementResource->meshTransformMode) {
    case 3:
        EfxElement_BuildMotionAlignmentMatrix(&curveWorkspace.motionAlignmentMatrix, element);
        MTX_Concat44((u8 *)element + 0x20c, &curveWorkspace.motionAlignmentMatrix, (u8 *)element + 0x20c);
        break;
    case 6:
        EfxElement_BuildMotionAlignmentMatrixFromPositions(&curveWorkspace.motionAlignmentMatrix, element, (u8 *)element + 0x80, (u8 *)element + 0x70);
        MTX_Concat44((u8 *)element + 0x20c, &curveWorkspace.motionAlignmentMatrix, (u8 *)element + 0x20c);
        break;
    }
    if (!elementResource->skipMatrixScaleApplication) MTX_ScaleApply44((u8 *)element + 0x20c, (u8 *)element + 0x20c, S(0x100), S(0x104), S(0x108));
    F(EfxMeshCurveVectorCarrier, 0x23c) = F(EfxMeshCurveVectorCarrier, 0x1f8);
    S(0x248) = 0x1000;
    EfxNode_ProcessActivationSlots(2, element);
}
