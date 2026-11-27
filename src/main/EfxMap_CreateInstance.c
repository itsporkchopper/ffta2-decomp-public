#include "types.h"

typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9[0x1b4 - 9];
    s32 f1b4, f1b8, f1bc;
    u8 pad1c0[4];
    u8 c4, c5, c6, c7;
    u8 pad1c8[8];
    u32 resourceGroup;
    u8 pad1d4[0x1ec - 0x1d4];
    u8 f1ec_0 : 1;
    u8 f1ed;
    u8 f1ee;
    u8 initialDataSize;
    u8 f1f0;
    u8 pad1f1;
    u16 nib : 4;
    u16 mid : 4;
    u16 b8 : 1;
    u8 pad1f4[0x204 - 0x1f4];
    u32 f204, f208;
    u8 pad20c[8];
    u32 f214, f218;
} EfxInstanceAccess;

typedef struct {
    u32 id;
    u32 f4;
    u32 resourceGroup;
    EfxInstanceAccess *instance;
    u8 pad10[8];
    s8 state;
    u8 pad19[3];
} EfxMapEntryAccess;

typedef struct {
    u8 typeIndex;
    u8 b;
    u8 pad2[2];
    u32 handle;
    u8 rest[0x22c - 8];
} EfxInstancePrototype;

extern EfxMapEntryAccess gEfxMapHandleEntries[8];
extern void Efx_SetTextureResourceHeapId(u32);
extern void Mem_SetAllocMode(u32);
extern void Efx_ResetTextureResourceHeapSelection(void);
extern void Mem_ResetAllocMode(void);
extern void MI_CpuFill8(void *, u32, u32);
extern void MI_CpuCopy8(void *, void *, u32);
extern EfxInstanceAccess *Efx_CreateInstance(EfxInstancePrototype *);

#pragma opt_strength_reduction off
u32 EfxMap_CreateInstance(u8 a, void *initialData, s32 initialDataSize, u32 handle)
{
    s32 i;
    EfxInstanceAccess *instance;
    EfxMapEntryAccess *entry;
    EfxInstancePrototype req;

    Efx_SetTextureResourceHeapId(2);
    Mem_SetAllocMode(4);
    i = 0;
    goto c;
bd:
    entry = &gEfxMapHandleEntries[i];
    if (entry->id == 0) {
        Efx_ResetTextureResourceHeapSelection();
        Mem_ResetAllocMode();
        return 0;
    }
    if (entry->id == handle) goto found;
    i++;
c:
    if (i < 8) goto bd;
found:
    if (i == 8) {
        Efx_ResetTextureResourceHeapSelection();
        Mem_ResetAllocMode();
        return 0;
    }
    if (entry->state < 5) {
        Efx_ResetTextureResourceHeapSelection();
        Mem_ResetAllocMode();
        return 0;
    }
    MI_CpuFill8(&req, 0, 0x22c);
    req.typeIndex = 3;
    req.b = 1;
    req.handle = handle;
    instance = Efx_CreateInstance(&req);
    if (instance != 0) {
    entry->instance = instance;
    entry->state = 6;
    instance->f8 = a;
    if (initialDataSize > 0) MI_CpuCopy8(initialData, (u8 *)instance + 0x10, initialDataSize);
    instance->initialDataSize = initialDataSize;
    instance->f1b4 = 0x1000;
    instance->f1b8 = 0x1000;
    instance->f1bc = 0x1000;
    instance->c4 = 0x1f;
    instance->c5 = 0x1f;
    instance->c6 = 0x1f;
    instance->c7 = 0x1f;
    instance->resourceGroup = entry->resourceGroup;
    instance->f1ed = 2;
    instance->f1ee = 1;
    instance->f1ec_0 = 1;
    instance->b8 = 1;
    instance->f1f0 = 1;
    instance->f204 = 0;
    instance->f208 = 0;
    instance->f214 = 0;
    instance->f218 = 0;
    Efx_ResetTextureResourceHeapSelection();
    Mem_ResetAllocMode();
    return entry->id;
    }
    Efx_ResetTextureResourceHeapSelection();
    Mem_ResetAllocMode();
    return 0;
}
