#include "types.h"

typedef struct G { void *buf; } G;
extern G *gEfxCurrentNodeResourceTableSlot;
extern void *Mem_AllocByCategory(s32 a, s32 b);
extern void MI_CpuFill8(void *p, s32 v, s32 n);

void EfxNodeResource_InitTable(void)
{
    G *tableState;
    void *resourceTable = Mem_AllocByCategory(0x200, 0);
    tableState = gEfxCurrentNodeResourceTableSlot;
    tableState->buf = resourceTable;
    MI_CpuFill8(gEfxCurrentNodeResourceTableSlot->buf, 0, 0x200);
}
