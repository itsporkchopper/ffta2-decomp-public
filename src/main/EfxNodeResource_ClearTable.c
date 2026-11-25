#include "types.h"

typedef struct G { s32 **resourceTable; } G;
extern G *gEfxCurrentNodeResourceTableSlot;
extern void Mem_FreeAny(s32 v);

void EfxNodeResource_ClearTable(void)
{
    s32 i;
    if (gEfxCurrentNodeResourceTableSlot->resourceTable == 0) return;
    i = 1;
    goto c;
b:
    if (gEfxCurrentNodeResourceTableSlot->resourceTable[i] != 0) {
        Mem_FreeAny((s32)gEfxCurrentNodeResourceTableSlot->resourceTable[i]);
        gEfxCurrentNodeResourceTableSlot->resourceTable[i] = 0;
    }
    i++;
c:
    if (i < 0x80) goto b;
}
