#include "types.h"
typedef struct { u32 a, b, c, d; } V4;
typedef struct {
    u8 pad0[8]; void *transformMatrix; u8 pad1[0x40 - 0xc];
    V4 localPosition, currentPosition, previousPosition;
    u8 pad2[0x1d0 - 0x70]; u32 f1d0, f1d4;
} O;
extern void Mtx_SetCurrent(void *a);
extern void Mtx_TransformPoint(V4 *a, V4 *b);
void EfxElement_UpdatePositionHistory(O *element)
{
    V4 transformedPosition;
    element->f1d4 = element->f1d0;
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
