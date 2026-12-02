#include "types.h"
#include "efx_element.h"
extern void Mtx_SetCurrent(void *source);
extern void Mtx_TransformPoint(EfxElementVec4 *sourcePoint, EfxElementVec4 *pointOut);
void EfxElement_UpdatePositionHistory(EfxElement *element)
{
    EfxElementVec4 transformedPosition;
    element->drawColor.rgba = element->colorModulation.rgba;
    if (element->transformMatrix != 0) {
        transformedPosition = element->localPosition;
        Mtx_SetCurrent(element->transformMatrix);
        Mtx_TransformPoint(&transformedPosition, &transformedPosition);
    } else {
        transformedPosition = element->localPosition;
    }
    element->previousPosition = element->currentPosition;
    element->currentPosition = transformedPosition;
}
