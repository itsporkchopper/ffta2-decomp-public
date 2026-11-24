#include "types.h"
typedef struct { s32 a, b, c, d; } V;
typedef struct { u8 pad0[8]; void *transformMatrix; u8 pad1[0x34]; V localPosition; V currentPosition; u8 pad2[0x26c - 0x60]; s32 f26c; } O;
extern void Vec3_AddTo(V *v, V *w);
extern void Mtx_SetCurrent(void);
extern void Mtx_TransformPoint(V *a, V *b);
void EfxElement_RefreshTransformedPosition(O *element)
{
    V transformedPosition = {0, 0, 0, 0};
    Vec3_AddTo(&transformedPosition, (V *)((u8 *)element + 0x40));
    if (element->transformMatrix != 0) {
        Mtx_SetCurrent();
        Mtx_TransformPoint(&transformedPosition, &transformedPosition);
    }
    element->currentPosition = transformedPosition;
    element->f26c = 0x1000;
}
