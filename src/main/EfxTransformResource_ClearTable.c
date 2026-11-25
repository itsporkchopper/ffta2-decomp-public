#include "types.h"

extern void Mem_FreeAny(void *p);

typedef struct { void **resources; } G;
extern G *gEfxCurrentTransformResourceTableSlot;

void EfxTransformResource_ClearTable(void)
{
    s32 i;
    if (gEfxCurrentTransformResourceTableSlot->resources == 0) return;
    i = 0;
    goto cond;
body:
    if (gEfxCurrentTransformResourceTableSlot->resources[i] != 0) {
        Mem_FreeAny(gEfxCurrentTransformResourceTableSlot->resources[i]);
        gEfxCurrentTransformResourceTableSlot->resources[i] = 0;
    }
    i++;
cond:
    if (i < 0x20) goto body;
}
