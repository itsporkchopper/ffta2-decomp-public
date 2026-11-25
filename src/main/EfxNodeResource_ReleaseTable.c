#include "types.h"

typedef struct H { void *resourceTable; } H;
typedef struct S { u8 pad0[2]; u8 b2 : 1; u8 b2b : 1; u8 b2c : 1; u8 pad3 : 5; u8 c3 : 1; u8 pad[0x23c - 4]; s32 f23c; } S;
extern S *gEfxCurrentResourceGroup;
extern H *gEfxCurrentNodeResourceTableSlot;
extern void Mem_FreeAny(void *p);
extern void EfxNodeResource_ClearTable(void);

void EfxNodeResource_ReleaseTable(void)
{
    S *resourceGroup = gEfxCurrentResourceGroup;
    if (resourceGroup->c3) {
        if (!resourceGroup->b2c && resourceGroup->f23c != 0) Mem_FreeAny((void *)resourceGroup->f23c);
        gEfxCurrentResourceGroup->f23c = 0;
    } else {
        EfxNodeResource_ClearTable();
    }
    Mem_FreeAny(gEfxCurrentNodeResourceTableSlot->resourceTable);
}
