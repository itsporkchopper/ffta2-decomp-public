#include "types.h"

extern void *EfxElementResource_Allocate(s32 idx, s32 kind, s32 size);
extern void MI_CpuCopy8(void *src, void *dst, s32 n);
extern void EfxElementResource_RelocateByKind(void *o, void *p);
extern s32 gEfxResourceRelocationBaseScratch;

typedef struct { u16 id; s8 kind; } H;

void *EfxElementResource_Copy(u8 *packedRecord, s32 payloadBytes)
{
    u16 kindValue = ((H *)packedRecord)->kind;
    u32 id = ((H *)packedRecord)->id;
    u8 *resource;
    s32 copyBytes = payloadBytes;
    resource = EfxElementResource_Allocate(id, kindValue, copyBytes);
    if (resource == 0) return 0;
    MI_CpuCopy8(packedRecord + 4, resource, copyBytes);
    EfxElementResource_RelocateByKind(resource, resource + gEfxResourceRelocationBaseScratch);
    return packedRecord + 4 + copyBytes;
}
