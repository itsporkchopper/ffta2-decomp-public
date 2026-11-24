#include "types.h"

typedef struct { u32 head; u32 tail; } G;
extern G *gEfxCurrentTransformList;

void EfxTransform_InitList(void)
{
    gEfxCurrentTransformList->head = 0;
    gEfxCurrentTransformList->tail = 0;
}
