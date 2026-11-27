#include "types.h"
typedef struct { s32 x, y, z, w; } EfxMotionAlignmentVectorCarrier;
typedef struct { EfxMotionAlignmentVectorCarrier rows[4]; } EfxMotionAlignmentMatrix4x4;
typedef struct { u8 pad0[4]; u8 *emittingNode; u8 pad1[0x24 - 8]; s32 wholeEvaluationAccumulator; u8 pad2[0x110 - 0x28]; EfxMotionAlignmentVectorCarrier motionDirection; EfxMotionAlignmentVectorCarrier basisReferenceVector; } EfxMotionAlignmentElementView;
extern void Vec3_SubtractInPlace(EfxMotionAlignmentVectorCarrier *destinationVector, EfxMotionAlignmentVectorCarrier *subtrahend);
extern s32 Vec3_CalculateMagnitude(EfxMotionAlignmentVectorCarrier *vector);
extern void Mtx_SetCurrent(void *sourceMatrix);
extern void Mtx_TransformPoint(EfxMotionAlignmentVectorCarrier *sourcePoint, EfxMotionAlignmentVectorCarrier *pointOut);
extern void Mtx_BuildBasisFromYDirection(EfxMotionAlignmentMatrix4x4 *out, EfxMotionAlignmentVectorCarrier *direction, EfxMotionAlignmentVectorCarrier *referenceVectorInOut);
EfxMotionAlignmentMatrix4x4 EfxElement_BuildMotionAlignmentMatrixFromPositions(EfxMotionAlignmentElementView *element, EfxMotionAlignmentVectorCarrier *previousPosition, EfxMotionAlignmentVectorCarrier *currentPosition)
{
    EfxMotionAlignmentVectorCarrier positionDifference;
    EfxMotionAlignmentMatrix4x4 alignmentMatrix;
    if (element->wholeEvaluationAccumulator != 0) {
        positionDifference = *currentPosition;
        Vec3_SubtractInPlace(&positionDifference, previousPosition);
        if ((float)Vec3_CalculateMagnitude(&positionDifference) > 0.001f) {
            element->motionDirection = positionDifference;
        }
    } else {
        element->motionDirection.x = 0;
        element->motionDirection.y = 0;
        element->basisReferenceVector.x = 0;
        element->basisReferenceVector.y = 0x1000;
        element->basisReferenceVector.z = 0;
        Mtx_SetCurrent(element->emittingNode + 0x2c);
        Mtx_TransformPoint(&element->basisReferenceVector, &element->basisReferenceVector);
    }
    Mtx_BuildBasisFromYDirection(&alignmentMatrix, &element->motionDirection, &element->basisReferenceVector);
    return alignmentMatrix;
}
