#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

typedef struct {
    u8 creationMode;
    u8 primaryBattleSlot;
    u8 skipCompletionWait;
    u8 useTrackedSlot;
    u8 trackingKey;
    u8 b5;
    u8 payload[1];
} EfxRequestedInstanceHeaderView;

typedef struct {
    u32 instanceHandle;
    u8 state;
    u8 sequenceResourceIndex;
    u8 trackingKey;
    u8 sequenceSelector;
} EfxTrackedInstanceEntryView;

typedef struct {
    u8 primaryBattleSlot;
    u8 pad1[3];
    u32 initialDataAddress;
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
} EfxRequestedPoolInstanceParameters;

extern EfxTrackedInstanceEntryView gEfxTrackedSequenceEntries[4];
extern struct {
    u8 pad[0x14];
    u32 currentHandle;
    u8 skipCompletionWait;
    u8 currentSequenceSelector;
} gEfxPoolSharedMagicResourceHandle[];
extern struct {
    u8 pad[0x80];
    u32 currentResourceKind;
} gEfxPoolResourceHeapOverrideIds;
extern void Map_PauseAllTextureAnimations(void);
extern u32 EfxCommon_CreateInstance(u32, void *, u32, u32);
extern void EfxCommon_SetSequenceArguments(u32, u8, u8);
extern u32 Efx_GetHandleStatus(u32);
extern void MI_CpuFill8(void *, u32, u32);
extern u32 EfxPool_CreateInstance(EfxRequestedPoolInstanceParameters *);

u32 Efx_CreateRequestedCurrentOrTrackedInstance(EfxRequestedInstanceHeaderView *request)
{
    u8 initialDataBuffer[12];
    EfxRequestedPoolInstanceParameters initialDataRequest;
    EfxRequestedPoolInstanceParameters coordinateRequest;
    s32 i;
    EfxTrackedInstanceEntryView *trackedEntry;

    Map_PauseAllTextureAnimations();
    if (request->useTrackedSlot != 0) {
        i = 0;
        goto c0;
b0:
        {
            trackedEntry = &gEfxTrackedSequenceEntries[i];
            if (trackedEntry->state == 1) {
                trackedEntry->state = 2;
                trackedEntry->trackingKey = request->trackingKey;
                if (request->creationMode == 1) {
                    i = 0;
                    goto c1;
b1:
                    initialDataBuffer[i] = request->payload[i];
                    i++;
c1:
                    if (i < request->b5) goto b1;
                    trackedEntry->instanceHandle = EfxCommon_CreateInstance(request->primaryBattleSlot, initialDataBuffer, request->b5, trackedEntry->sequenceResourceIndex);
                } else if (request->creationMode == 2) {
                    trackedEntry->instanceHandle = EfxCommon_CreateInstance(request->primaryBattleSlot, 0, 0, trackedEntry->sequenceResourceIndex);
                    EfxCommon_SetSequenceArguments(trackedEntry->instanceHandle, request->b5, request->payload[0]);
                }
                return 1;
            }
            i++;
        }
c0:
        if (i < 4) goto b0;
        return 0;
    }
    if (gEfxPoolSharedMagicResourceHandle[0].currentHandle == 0) {
        return 0;
    }
    if (gEfxPoolResourceHeapOverrideIds.currentResourceKind != 0) {
        if (Efx_GetHandleStatus(gEfxPoolSharedMagicResourceHandle[0].currentHandle) != 2) {
            return 0;
        }
    }
    gEfxPoolSharedMagicResourceHandle[0].skipCompletionWait = request->skipCompletionWait;
    if (request->creationMode == 1) {
        i = 0;
        goto c2;
b2:
        initialDataBuffer[i] = request->payload[i];
        i++;
c2:
        if (i < request->b5) goto b2;
        switch (gEfxPoolResourceHeapOverrideIds.currentResourceKind) {
        case 0:
            gEfxPoolSharedMagicResourceHandle[0].currentHandle = EfxCommon_CreateInstance(request->primaryBattleSlot, initialDataBuffer, request->b5, gEfxPoolSharedMagicResourceHandle[0].currentHandle);
            return 1;
        case 1:
        case 3:
            MI_CpuFill8(&initialDataRequest, 0, 0x30);
            initialDataRequest.primaryBattleSlot = request->primaryBattleSlot;
            initialDataRequest.initialDataAddress = (u32)initialDataBuffer;
            initialDataRequest.initialDataSize = request->b5;
            initialDataRequest.handle = gEfxPoolSharedMagicResourceHandle[0].currentHandle;
            EfxPool_CreateInstance(&initialDataRequest);
            return 1;
        }
    } else if (request->creationMode == 2) {
        switch (gEfxPoolResourceHeapOverrideIds.currentResourceKind) {
        case 0:
            gEfxPoolSharedMagicResourceHandle[0].currentHandle = EfxCommon_CreateInstance(request->primaryBattleSlot, 0, 0, gEfxPoolSharedMagicResourceHandle[0].currentHandle);
            EfxCommon_SetSequenceArguments(gEfxPoolSharedMagicResourceHandle[0].currentHandle, request->b5, request->payload[0]);
            return 1;
        case 1:
        case 3:
            MI_CpuFill8(&coordinateRequest, 0, 0x30);
            coordinateRequest.primaryBattleSlot = request->primaryBattleSlot;
            coordinateRequest.cameraFocusTileX = request->b5;
            coordinateRequest.cameraFocusTileY = request->payload[0];
            coordinateRequest.handle = gEfxPoolSharedMagicResourceHandle[0].currentHandle;
            EfxPool_CreateInstance(&coordinateRequest);
            return 1;
        }
    }
    return 0;
}
