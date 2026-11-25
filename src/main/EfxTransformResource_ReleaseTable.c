#include "types.h"

extern void Mem_FreeAny(void *p);
extern void EfxTransformResource_ClearTable(void);

typedef struct { u32 f0 : 8; } B;
typedef struct { u8 pad0[3]; u8 flag : 1; u8 pad1[0x240]; void *packedTransformBlock; } A;
typedef struct { void *resources; } G;
extern A *gEfxCurrentResourceGroup;
extern G *gEfxCurrentTransformResourceTableSlot;

void EfxTransformResource_ReleaseTable(void)
{
    if (gEfxCurrentResourceGroup->flag) {
        if (gEfxCurrentResourceGroup->packedTransformBlock != 0) {
            Mem_FreeAny(gEfxCurrentResourceGroup->packedTransformBlock);
            gEfxCurrentResourceGroup->packedTransformBlock = 0;
        }
    } else {
        EfxTransformResource_ClearTable();
    }
    Mem_FreeAny(gEfxCurrentTransformResourceTableSlot->resources);
}
