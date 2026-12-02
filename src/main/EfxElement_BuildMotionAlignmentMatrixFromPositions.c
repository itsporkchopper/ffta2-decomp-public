#include "types.h"
#include "efx_node.h"
extern void Vec3_SubtractInPlace(EfxElementVec4 *destinationVector, EfxElementVec4 *subtrahend);
extern s32 Vec3_CalculateMagnitude(EfxElementVec4 *vector);
extern void Mtx_SetCurrent(void *sourceMatrix);
extern void Mtx_TransformPoint(EfxElementVec4 *sourcePoint, EfxElementVec4 *pointOut);
extern void Mtx_BuildBasisFromYDirection(EfxElementMatrix *out, EfxElementVec4 *direction, EfxElementVec4 *referenceVectorInOut);
EfxElementMatrix EfxElement_BuildMotionAlignmentMatrixFromPositions(EfxElement *element, EfxElementVec4 *previousPosition, EfxElementVec4 *currentPosition)
{
    EfxElementVec4 positionDifference;
    EfxElementMatrix alignmentMatrix;
    if (element->wholeEvaluationAccumulator != 0) {
        positionDifference = *currentPosition;
        Vec3_SubtractInPlace(&positionDifference, previousPosition);
        if ((float)Vec3_CalculateMagnitude(&positionDifference) > 0.001f) {
            element->motionDirection = positionDifference;
        }
    } else {
        element->motionDirection.x = 0;
        element->motionDirection.y = 0;
        element->basisReference.x = 0;
        element->basisReference.y = 0x1000;
        element->basisReference.z = 0;
        Mtx_SetCurrent(&element->node->emissionMatrix);
        Mtx_TransformPoint(&element->basisReference, &element->basisReference);
    }
    Mtx_BuildBasisFromYDirection(&alignmentMatrix, &element->motionDirection, &element->basisReference);
    return alignmentMatrix;
}
