#include "types.h"
#include "efx_element.h"
extern void Vec3_AddTo(EfxElementVec4 *destination, EfxElementVec4 *addend);
extern void Mtx_SetCurrent(void *source);
extern void Mtx_TransformPoint(EfxElementVec4 *sourcePoint, EfxElementVec4 *pointOut);
void EfxElement_RefreshTransformedPosition(EfxOrthographicElement *element)
{
    EfxElementVec4 transformedPosition = {0, 0, 0, 0};
    Vec3_AddTo(&transformedPosition, &element->base.localPosition);
    if (element->base.transformMatrix != 0) {
        Mtx_SetCurrent(element->base.transformMatrix);
        Mtx_TransformPoint(&transformedPosition, &transformedPosition);
    }
    element->base.currentPosition = transformedPosition;
    element->unk_26c = 0x1000;
}
