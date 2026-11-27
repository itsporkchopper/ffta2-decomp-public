#include "types.h"

typedef struct EfxPoolHandleBits {
    u32 slotIndex : 6;
    u32 mid : 22;
    u32 f : 4;
} EfxPoolHandleBits;

typedef struct EfxPoolEntryAccess {
    u32 handle;
    u32 resourceGroup;
    struct EfxInstanceAccess *instance;
    u32 pad[2];
    u16 resourceId;
    u8 state : 4;
    u8 hi16 : 4;
    u8 b17;
    struct EfxPoolEntryAccess *next;
    struct EfxPoolEntryAccess *prev;
    u8 sequenceResourceIndex;
    u8 pad21[3];
    u32 w24;
} EfxPoolEntryAccess;

typedef struct {
    EfxPoolEntryAccess entries[16];
    EfxPoolEntryAccess *first;
    EfxPoolEntryAccess *last;
    EfxPoolEntryAccess *free;
} EfxPoolAccess;

typedef struct {
    u8 b0;
    u8 pad1[3];
    u32 initialData;
    u32 initialDataSize;
    u32 handle;
    u32 w10;
    u32 w14;
    u32 w18;
    u32 w1c;
    u8 b20;
    u8 b21;
    u8 pad22[2];
    u32 w24;
    u32 w28;
    u32 w2c;
} EfxPoolInstanceRequest;

typedef struct {
    u8 typeIndex;
    u8 b;
    u8 pad2[2];
    u32 handle;
    u8 pad8[0x224];
} EfxInstancePrototype;

typedef struct EfxInstanceAccess {
    u8 pad0[8];
    u8 b8;
    u8 pad9[7];
    u8 data[0x1a4];
    u32 w1b4;
    u32 w1b8;
    u32 w1bc;
    u8 pad1c0[4];
    u8 b1c4;
    u8 b1c5;
    u8 b1c6;
    u8 b1c7;
    u8 pad1c8[8];
    u32 resourceGroup;
    u8 pad1d4[0x18];
    u8 f1ec : 1;
    u8 g1ec : 7;
    u8 b1ed;
    u8 b1ee;
    u8 initialDataSize;
    u8 sequenceResourceIndex;
    u8 pad1f1;
    u16 h1f2;
    u8 pad1f4[0x10];
    u32 w204;
    u32 w208;
    u32 w20c;
    u32 w210;
    u32 w214;
    u32 w218;
    u8 b21c;
    u8 b21d;
    u8 pad21e[6];
    u32 w224;
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
    u32 rest : 25;
} EfxInstanceAccess;

extern EfxPoolAccess data_02128068;
extern void DualScreen3D_StartEffectTask(void);
extern void DualScreen3D_SetEffectRequest(EfxPoolInstanceRequest *);
extern void MI_CpuFill8(void *, u32, u32);
extern EfxInstanceAccess *Efx_CreateInstance(EfxInstancePrototype *);
extern void MI_CpuCopy8(u32, void *, u32);
extern void Efx_SetSceneRuntimeState(u32);

static inline EfxPoolEntryAccess *find(u32 handle)
{
    EfxPoolEntryAccess *entry;
    EfxPoolHandleBits *handleBits = (EfxPoolHandleBits *)&handle;
    if (handleBits->slotIndex >= 16) {
        entry = 0;
    } else {
        entry = &data_02128068.entries[handleBits->slotIndex];
        if (entry->handle != handle) {
            entry = 0;
        }
    }
    return entry;
}

u32 EfxPool_CreateInstance(EfxPoolInstanceRequest *request)
{
    EfxPoolEntryAccess *entry;
    EfxInstanceAccess *instance;
    EfxInstancePrototype prototype;

    if (request->handle == -1) {
        DualScreen3D_StartEffectTask();
        DualScreen3D_SetEffectRequest(request);
        return -1;
    }
    entry = find(request->handle);
    if (entry == 0) {
        return 0;
    }
    if (entry->state != 5) {
        return 0;
    }
    MI_CpuFill8(&prototype, 0, 0x22c);
    prototype.typeIndex = 1;
    prototype.b = 1;
    prototype.handle = request->handle;
    instance = Efx_CreateInstance(&prototype);
    if (instance != 0) {
    entry->instance = instance;
    entry->state = 6;
    instance->b8 = request->b0;
    MI_CpuCopy8(request->initialData, instance->data, request->initialDataSize);
    instance->initialDataSize = request->initialDataSize;
    instance->w1b4 = 0x1000;
    instance->w1b8 = 0x1000;
    instance->w1bc = 0x1000;
    instance->b1c4 = 0x1f;
    instance->b1c5 = 0x1f;
    instance->b1c6 = 0x1f;
    instance->b1c7 = 0x1f;
    instance->resourceGroup = entry->resourceGroup;
    instance->b1ed = 2;
    instance->b1ee = 1;
    instance->f1ec = 1;
    instance->h1f2 |= 0x100;
    instance->sequenceResourceIndex = entry->sequenceResourceIndex;
    instance->w204 = request->w10;
    instance->w208 = request->w14;
    instance->w20c = request->w18;
    instance->w210 = request->w1c;
    instance->w214 = 0;
    instance->w218 = request->w2c;
    instance->b21c = request->b20;
    instance->b21d = request->b21;
    if (request->w24 & 1) {
        instance->f0 = 1;
    } else {
        instance->f0 = 0;
    }
    if (request->w24 & 2) {
        instance->f1 = 1;
    } else {
        instance->f1 = 0;
    }
    if (request->w24 & 4) {
        instance->f2 = 1;
    } else {
        instance->f2 = 0;
    }
    if (entry->resourceId == 0xa7 && entry->sequenceResourceIndex == 1 && instance->f1 + instance->f2 == 1) {
        instance->f5 = 1;
    } else if (entry->resourceId == 0x7a || entry->resourceId == 0x16e) {
        instance->f5 = instance->f1;
        instance->f6 = instance->f2;
    } else {
        instance->f5 = 0;
    }
    if (request->w24 & 8) {
        Efx_SetSceneRuntimeState(1);
    }
    instance->w224 = request->w28;
    return entry->handle;
    }
    return 0;
}
