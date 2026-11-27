#include "types.h"

typedef struct EfxPoolHandleBits {
    u32 slotIndex : 6;
    u32 handleGeneration : 22;
    u32 handleType : 4;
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
    u32 resourceKind;
} EfxPoolEntryAccess;

typedef struct {
    EfxPoolEntryAccess entries[16];
    EfxPoolEntryAccess *activeHead;
    EfxPoolEntryAccess *activeTail;
    EfxPoolEntryAccess *freeHead;
} EfxPoolAccess;

typedef struct {
    u8 primaryBattleSlot;
    u8 pad1[3];
    u32 initialData;
    u32 initialDataSize;
    u32 handle;
    u32 attachmentSignalCallbackAddress;
    u32 attachmentSignalArgument;
    u32 primarySignalCallbackAddress;
    u32 primarySignalArgument;
    u8 cameraFocusTileX;
    u8 cameraFocusTileY;
    u8 pad22[2];
    u32 instanceCreationFlags;
    u32 attachmentSignalMask;
    u32 spriteAlphaMultiplierAddress;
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
    u8 primaryBattleSlot;
    u8 pad9[7];
    u8 data[0x1a4];
    u32 w1b4;
    u32 w1b8;
    u32 w1bc;
    u8 pad1c0[4];
    u8 redModulation;
    u8 greenModulation;
    u8 blueModulation;
    u8 alphaModulation;
    u8 pad1c8[8];
    u32 resourceGroup;
    u8 pad1d4[0x18];
    u8 requestReleaseAfterSequenceCompletion : 1;
    u8 g1ec : 7;
    u8 playbackState;
    u8 b1ee;
    u8 initialDataSize;
    u8 sequenceResourceIndex;
    u8 pad1f1;
    u16 h1f2;
    u8 pad1f4[0x10];
    u32 attachmentSignalCallbackAddress;
    u32 attachmentSignalArgument;
    u32 primarySignalCallbackAddress;
    u32 primarySignalArgument;
    u32 drawTransformMatrixAddress;
    u32 spriteAlphaMultiplierAddress;
    u8 cameraFocusTileX;
    u8 cameraFocusTileY;
    u8 pad21e[6];
    u32 attachmentSignalMask;
    u32 collectAttachmentAlphaExclusions : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
    u32 f4 : 1;
    u32 mirrorDrawX : 1;
    u32 mirrorDrawY : 1;
    u32 rest : 25;
} EfxInstanceAccess;

extern EfxPoolAccess gEfxPoolEntryAndLoadStatePrefix;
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
        entry = &gEfxPoolEntryAndLoadStatePrefix.entries[handleBits->slotIndex];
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
    instance->primaryBattleSlot = request->primaryBattleSlot;
    MI_CpuCopy8(request->initialData, instance->data, request->initialDataSize);
    instance->initialDataSize = request->initialDataSize;
    instance->w1b4 = 0x1000;
    instance->w1b8 = 0x1000;
    instance->w1bc = 0x1000;
    instance->redModulation = 0x1f;
    instance->greenModulation = 0x1f;
    instance->blueModulation = 0x1f;
    instance->alphaModulation = 0x1f;
    instance->resourceGroup = entry->resourceGroup;
    instance->playbackState = 2;
    instance->b1ee = 1;
    instance->requestReleaseAfterSequenceCompletion = 1;
    instance->h1f2 |= 0x100;
    instance->sequenceResourceIndex = entry->sequenceResourceIndex;
    instance->attachmentSignalCallbackAddress = request->attachmentSignalCallbackAddress;
    instance->attachmentSignalArgument = request->attachmentSignalArgument;
    instance->primarySignalCallbackAddress = request->primarySignalCallbackAddress;
    instance->primarySignalArgument = request->primarySignalArgument;
    instance->drawTransformMatrixAddress = 0;
    instance->spriteAlphaMultiplierAddress = request->spriteAlphaMultiplierAddress;
    instance->cameraFocusTileX = request->cameraFocusTileX;
    instance->cameraFocusTileY = request->cameraFocusTileY;
    if (request->instanceCreationFlags & 1) {
        instance->collectAttachmentAlphaExclusions = 1;
    } else {
        instance->collectAttachmentAlphaExclusions = 0;
    }
    if (request->instanceCreationFlags & 2) {
        instance->f1 = 1;
    } else {
        instance->f1 = 0;
    }
    if (request->instanceCreationFlags & 4) {
        instance->f2 = 1;
    } else {
        instance->f2 = 0;
    }
    if (entry->resourceId == 0xa7 && entry->sequenceResourceIndex == 1 && instance->f1 + instance->f2 == 1) {
        instance->mirrorDrawX = 1;
    } else if (entry->resourceId == 0x7a || entry->resourceId == 0x16e) {
        instance->mirrorDrawX = instance->f1;
        instance->mirrorDrawY = instance->f2;
    } else {
        instance->mirrorDrawX = 0;
    }
    if (request->instanceCreationFlags & 8) {
        Efx_SetSceneRuntimeState(1);
    }
    instance->attachmentSignalMask = request->attachmentSignalMask;
    return entry->handle;
    }
    return 0;
}
