#include "types.h"

extern void EfxElementResource_RelocateByKind(void *o, void *p);
extern s32 gEfxResourceRelocationBaseScratch;

typedef struct { u8 pad[0x42]; u16 id; u8 kind; } O;
typedef struct { O **tab; } G;
extern G *gEfxCurrentElementResourceTableSlot;
typedef struct { u16 id; s8 kind; } H;

void *EfxElementResource_Bind(u8 *packedRecord, s32 payloadBytes)
{
    u32 id = ((H *)packedRecord)->id;
    s32 kindValue = ((H *)packedRecord)->kind;
    O *resource = (O *)(packedRecord + 4);
    resource->kind = kindValue;
    resource->id = id;
    gEfxCurrentElementResourceTableSlot->tab[id] = resource;
    EfxElementResource_RelocateByKind(resource, (u8 *)resource + gEfxResourceRelocationBaseScratch);
    return packedRecord + 4 + payloadBytes;
}
