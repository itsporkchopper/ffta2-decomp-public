#include "types.h"
#include "efx_element.h"
extern EfxElementMatrix EfxElement_BuildMotionAlignmentMatrixFromPositions(EfxElement *element, EfxElementVec4 *previousPosition, EfxElementVec4 *currentPosition);
EfxElementMatrix EfxElement_BuildMotionAlignmentMatrix(EfxElement *element)
{
    return EfxElement_BuildMotionAlignmentMatrixFromPositions(element, &element->previousPosition, &element->currentPosition);
}
