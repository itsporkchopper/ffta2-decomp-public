#include "wireless_wm_fifo_buffers.h"

typedef char *va_list;
#define va_start(ap, p) ((ap) = (va_list)(((u32)&(p)) & ~3) + 4)
#define va_arg(ap, t) (*(t *)(((ap) += 4) - 4))

struct WmFifoCallbackMessageView;
typedef void (*WmFifoCallback)(struct WmFifoCallbackMessageView *);

typedef struct WmFifoCallbackMessageView {
    u16 type;
    u16 f2;
    u16 f4;
    u16 f6;
    u8 *f8;
    u16 fa;
    u16 fc;
    u16 fe;
    u16 f10;
    u16 f12;
    u16 f14;
    u8 pad16[6];
    u16 f1c;
    u16 pad1e;
} WmFifoCallbackMessageView;

/* The work area WmInitCore carves from the caller's 32-byte aligned buffer. */
typedef struct {
    u8 *arm7Buffer;                                /* work + 0x200 */
    u8 *sharedBuffer;                              /* arm7Buffer + 0x300; 0x800 bytes */
    u32 field08;
    u8 *buffer0c;                                  /* sharedBuffer + 0x800; 0x100 bytes */
    WmFifoCallbackMessageView *fifoReceiveBuffer;  /* buffer0c + 0x100; 0x100 bytes */
    u16 dmaChannel;
    u16 field16;                                   /* WmReceiveFifo invalidates sharedBuffer while 0 */
    WmFifoCallback commandCallbacks[0x2c];
    WmFifoCallback indicationCallback;
    WmFifoCallback portCallbacks[16];
    u32 portCallbackArguments[16];
    u32 connectedAidBitmap;
    u16 aid;
} WmSystemWork;

/* The port notification WmReceiveFifo builds for every port callback; 0x44 bytes. */
typedef struct {
    u16 callbackType;
    u16 f52;
    u16 portEventCode;
    u16 portIndex;
    u32 f58;
    u32 f5c;
    u16 f60;
    u16 f62;
    u8 portCallbackMetadata[6];  /* gWirelessPortCallbackMetadataStorage */
    u16 f6a;
    u32 callbackArgument;
    u16 aid;
    u16 connectedAidBitmap;
    u8 portCallbackTail[0x18];   /* gWirelessPortCallbackTailStorage */
    u16 f8c;
    u16 pad8e;
    u16 f90;
    u16 f92;
} WmPortCallbackRecord;

typedef struct {
    u16 initialized;
    u16 pad02;
    WmSystemWork *systemWork;
    u8 commandBufferQueueStorage[0x20];  /* bufMsgQ */
    void *commandBufferMessages[10];     /* bufMsg */
    WmPortCallbackRecord portCallback;   /* gWirelessPortCallbackHeaderStorage */
} WmDriverState;

// linker-alias: bufMsgQ gWirelessDriverState 0x8 .bss
// linker-alias: bufMsg gWirelessDriverState 0x28 .bss
// linker-alias: gWirelessPortCallbackHeaderStorage gWirelessDriverState 0x50 .bss
// linker-alias: gWirelessPortCallbackMetadataStorage gWirelessDriverState 0x64 .bss
// linker-alias: gWirelessPortCallbackTailStorage gWirelessDriverState 0x74 .bss
WmDriverState gWirelessDriverState;
extern u8 bufMsgQ[];
extern u8 bufMsg[];
extern u8 gWirelessPortCallbackHeaderStorage[];
extern u8 gWirelessPortCallbackMetadataStorage[];
extern u8 gWirelessPortCallbackTailStorage[];

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 v);
extern void PXI_Init(void);
extern s32 PXI_IsCallbackReady(s32 a, s32 b);
extern void PXI_SetFifoRecvCallback(s32 tag, void *callback);
extern s32 PXI_SendWordByFifo(s32 a, void *b, s32 c);
extern void DC_InvalidateRange(void *address, u32 byteCount);
extern void DC_StoreRange(void *address, u32 byteCount);
extern void MI_DmaFill32(u32 a, void *dst, s32 val, u32 size);
extern void MI_CpuFill8(void *destination, s32 fillValue, u32 byteCount);
extern void MI_CpuCopy8(void *src, void *dst, u32 byteCount);
extern void MIi_CpuCopy16(void *source, void *destination, s32 byteCount);
extern void MIi_CpuClear16(void *fillValue, void *destination, s32 byteCount);
extern void OS_InitMessageQueue(void *queue, void *msgArray, s32 msgCount);
extern void OS_SendMessage(void *a, void *msg, s32 block);
extern s32 OS_ReceiveMessage(void *queue, void **messageOut, s32 flags);
extern void OS_JamMessage(void *queue, void *message, s32 flags);
extern void OS_Terminate(void);

s32 WmInitCore(u32 *workBuffer, u32 dmaChannel, u32 byteCount);
s32 WM_Finish(void);
s32 WMi_CheckInitialized(void);
s32 WMi_CheckStateEx(u32 stateCount, ...);
void WmReceiveFifo(void *unused, u8 *message, s32 fifoError);
void WmClearFifoRecvFlag(void);

s32 WM_Init(s32 workBuffer, s32 dmaChannel)
{
    s32 initResult = WmInitCore((u32 *)workBuffer, dmaChannel, 0xf00);
    if (initResult != 0) return initResult;
    gWirelessDriverState.systemWork->field16 = 0;
    return initResult;
}

#pragma opt_strength_reduction off
s32 WmInitCore(u32 *workBuffer, u32 dmaChannel, u32 byteCount)
{
    u32 interruptState = OS_DisableInterrupts();
    s32 i;
    if (gWirelessDriverState.initialized != 0) {
        OS_RestoreInterrupts(interruptState);
        return 3;
    }
    if (workBuffer == 0) {
        OS_RestoreInterrupts(interruptState);
        return 6;
    }
    if (dmaChannel > 3) {
        OS_RestoreInterrupts(interruptState);
        return 6;
    }
    if ((u32)workBuffer & 0x1f) {
        OS_RestoreInterrupts(interruptState);
        return 6;
    }
    PXI_Init();
    if (PXI_IsCallbackReady(10, 1) == 0) {
        OS_RestoreInterrupts(interruptState);
        return 4;
    }
    DC_InvalidateRange(workBuffer, byteCount);
    MI_DmaFill32(dmaChannel, workBuffer, 0, byteCount);
    gWirelessDriverState.systemWork = (WmSystemWork *)workBuffer;
    workBuffer[0] = (u32)workBuffer + 0x200;
    gWirelessDriverState.systemWork->sharedBuffer = gWirelessDriverState.systemWork->arm7Buffer + 0x300;
    gWirelessDriverState.systemWork->buffer0c = gWirelessDriverState.systemWork->sharedBuffer + 0x800;
    gWirelessDriverState.systemWork->fifoReceiveBuffer =
        (WmFifoCallbackMessageView *)(gWirelessDriverState.systemWork->buffer0c + 0x100);
    WmClearFifoRecvFlag();
    gWirelessDriverState.systemWork->dmaChannel = dmaChannel;
    gWirelessDriverState.systemWork->connectedAidBitmap = 0;
    gWirelessDriverState.systemWork->aid = 0;
    i = 0;
    goto c1;
b1:
    gWirelessDriverState.systemWork->portCallbacks[i] = 0;
    gWirelessDriverState.systemWork->portCallbackArguments[i] = 0;
    i++;
c1:
    if (i < 16) goto b1;
    OS_InitMessageQueue(bufMsgQ, bufMsg, 10);
    i = 0;
    goto c2;
b2:
    fifoBuf[i].commandWord = 0x8000;
    DC_StoreRange(&fifoBuf[i], 2);
    OS_SendMessage(bufMsgQ, &fifoBuf[i], 1);
    i++;
c2:
    if (i < 10) goto b2;
    PXI_SetFifoRecvCallback(10, WmReceiveFifo);
    gWirelessDriverState.initialized = 1;
    OS_RestoreInterrupts(interruptState);
    return 0;
}
#pragma opt_strength_reduction reset

s32 WM_Finish(void)
{
    u32 interruptState = OS_DisableInterrupts();
    s32 stateResult;
    if (WMi_CheckInitialized() != 0) {
        OS_RestoreInterrupts(interruptState);
        return 3;
    }
    stateResult = WMi_CheckStateEx(1, 0);
    if (stateResult != 0) return stateResult;
    WmClearFifoRecvFlag();
    PXI_SetFifoRecvCallback(10, 0);
    gWirelessDriverState.systemWork = 0;
    gWirelessDriverState.initialized = 0;
    OS_RestoreInterrupts(interruptState);
    return 0;
}

void WMi_SetCallbackTable(s32 commandId, u32 callbackTable)
{
    gWirelessDriverState.systemWork->commandCallbacks[commandId] = (WmFifoCallback)callbackTable;
}

u16 *WmGetCommandBuffer4Arm7(void)
{
    u16 *message;
    if (OS_ReceiveMessage(bufMsgQ, (void **)&message, 0) == 0) return 0;
    DC_InvalidateRange(message, 2);
    if (*message & 0x8000) return message;
    OS_JamMessage(bufMsgQ, message, 1);
    return 0;
}

#pragma opt_lifetimes off
s32 WMi_SendCommand(u16 id, u16 argumentCount, ...)
{
    va_list arguments; u16 *commandBuffer; s32 argumentIndex; s32 fifoResult;
    if ((commandBuffer = WmGetCommandBuffer4Arm7()) == 0) return 8;
    commandBuffer[0] = id;
    va_start(arguments, argumentCount);
    for (argumentIndex = 0; argumentIndex < argumentCount; argumentIndex++) ((u32 *)commandBuffer)[argumentIndex + 1] = va_arg(arguments, u32);
    DC_StoreRange(commandBuffer, 0x100);
    fifoResult = PXI_SendWordByFifo(10, commandBuffer, 0);
    OS_SendMessage(bufMsgQ, commandBuffer, 1);
    if (fifoResult < 0) return 8;
    return 2;
}
#pragma opt_lifetimes reset

s32 WMi_SendCommandDirect(void *commandData, u32 commandLength)
{
    u16 *commandBuffer;
    s32 fifoResult;
    commandBuffer = WmGetCommandBuffer4Arm7();
    if (commandBuffer == 0) return 8;
    MI_CpuCopy8(commandData, commandBuffer, commandLength);
    DC_StoreRange(commandBuffer, commandLength);
    fifoResult = PXI_SendWordByFifo(10, commandBuffer, 0);
    OS_SendMessage(bufMsgQ, commandBuffer, 1);
    if (fifoResult < 0) return 8;
    return 2;
}

void *WMi_GetSystemWork(void)
{
    return gWirelessDriverState.systemWork;
}

s32 WMi_CheckInitialized(void)
{
    if (gWirelessDriverState.initialized != 0) return 0;
    return 3;
}

s32 WMi_CheckIdle(void)
{
    s32 initResult = WMi_CheckInitialized();
    if (initResult != 0) return initResult;
    DC_InvalidateRange(gWirelessDriverState.systemWork->sharedBuffer, 2);
    return (*(u16 *)gWirelessDriverState.systemWork->sharedBuffer <= 1) ? 3 : 0;
}

s32 WMi_CheckStateEx(u32 stateCount, ...)
{
    s32 result;
    u16 currentState;
    va_list stateArguments;
    result = WMi_CheckInitialized();
    if (result != 0) return result;
    DC_InvalidateRange(gWirelessDriverState.systemWork->sharedBuffer, 2);
    currentState = *(u16 *)gWirelessDriverState.systemWork->sharedBuffer;
    va_start(stateArguments, stateCount);
    result = 3;
    if (stateCount == 0) return result;
    do {
        if (va_arg(stateArguments, u32) == currentState) result = 0;
    } while (--stateCount != 0);
    return result;
}

void WmReceiveFifo(void *unused, u8 *message, s32 fifoError)
{
    WmSystemWork *callbackState = gWirelessDriverState.systemWork;
    u32 commandId;
    u16 portEventCode;
    u16 r6;
    u16 aid;
    u16 w;
    u8 *portCallbackTailSource;
    u8 *portCallbackMetadataSource;
    u16 r8;
    u16 r9;
    if (fifoError != 0) return;
    DC_InvalidateRange(callbackState->fifoReceiveBuffer, 0x100);
    if (callbackState->field16 == 0) DC_InvalidateRange(callbackState->sharedBuffer, 0x800);
    if (message != (u8 *)callbackState->fifoReceiveBuffer) DC_InvalidateRange(message, 0x100);
    if (*(u16 *)message >= 0x2c) {
        if (*(u16 *)message == 0x80) {
            if (*(u16 *)(message + 2) == 0x13) OS_Terminate();
            if (callbackState->indicationCallback != 0) callbackState->indicationCallback((WmFifoCallbackMessageView *)message);
        } else if (*(u16 *)message == 0x82) {
            if (callbackState->portCallbacks[*(u16 *)(message + 6)] != 0) {
                *(u32 *)(message + 0x1c) = callbackState->portCallbackArguments[*(u16 *)(message + 6)];
                *(u16 *)(message + 0x22) = callbackState->connectedAidBitmap;
                DC_InvalidateRange(*(u8 **)(message + 8), *(u16 *)(callbackState->sharedBuffer + 0x72));
                callbackState->portCallbacks[*(u16 *)(message + 6)]((WmFifoCallbackMessageView *)message);
            }
        } else if (*(u16 *)message == 0x81) {
            WmFifoCallback packetCallback;
            *(u16 *)message = 0xf;
            packetCallback = *(WmFifoCallback *)(message + 0x1c);
            if (packetCallback != 0) packetCallback((WmFifoCallbackMessageView *)message);
        }
    } else {
        if (*(u16 *)message == 0xe && (u16)(*(u16 *)(message + 4) + 0xfff5) <= 1 && *(u16 *)(message + 2) == 0) {
            DC_InvalidateRange(*(u8 **)(message + 8), *(u16 *)(callbackState->sharedBuffer + 0x72));
        }
        commandId = *(u16 *)message;
        if (commandId == 2 && *(u16 *)(message + 2) == 0) {
            WmFifoCallback finishCallback = callbackState->commandCallbacks[commandId];
            WM_Finish();
            if (finishCallback == 0) return;
            finishCallback((WmFifoCallbackMessageView *)message);
            return;
        }
        if (callbackState->commandCallbacks[commandId] != 0) {
            callbackState->commandCallbacks[commandId]((WmFifoCallbackMessageView *)message);
            if (gWirelessDriverState.initialized == 0) return;
        }
        if (*(u16 *)message == 8 || *(u16 *)message == 0xc) {
            if (*(u16 *)message == 8) {
                portCallbackMetadataSource = message + 0xa;
                portEventCode = *(u16 *)(message + 8);
                r6 = *(u16 *)(message + 0x10);
                w = *(u16 *)(message + 0x12);
                portCallbackTailSource = message + 0x14;
                aid = 0;
                r8 = *(u16 *)(message + 0x2c);
                r9 = *(u16 *)(message + 0x2e);
            } else if (*(u16 *)message == 0xc) {
                portEventCode = *(u16 *)(message + 8);
                aid = *(u16 *)(message + 0xa);
                w = *(u16 *)(message + 0xc);
                portCallbackTailSource = (u8 *)(r6 = 0);
                portCallbackMetadataSource = message + 0x10;
                r8 = *(u16 *)(message + 0x16);
                r9 = *(u16 *)(message + 0x18);
            }
            if (portEventCode == 7 || portEventCode == 9 || portEventCode == 0x1a) {
                if (portEventCode == 7) callbackState->connectedAidBitmap = callbackState->connectedAidBitmap | (1 << r6);
                else callbackState->connectedAidBitmap = callbackState->connectedAidBitmap & ~(1 << r6);
                callbackState->aid = aid;
                MI_CpuFill8(gWirelessPortCallbackHeaderStorage, 0, 0x44);
                gWirelessDriverState.portCallback.callbackType = 0x82;
                gWirelessDriverState.portCallback.f52 = 0;
                gWirelessDriverState.portCallback.portEventCode = portEventCode;
                gWirelessDriverState.portCallback.f58 = 0;
                gWirelessDriverState.portCallback.f5c = 0;
                gWirelessDriverState.portCallback.f60 = 0;
                gWirelessDriverState.portCallback.f62 = r6;
                gWirelessDriverState.portCallback.aid = aid;
                gWirelessDriverState.portCallback.connectedAidBitmap = callbackState->connectedAidBitmap;
                gWirelessDriverState.portCallback.f6a = 0xffff;
                gWirelessDriverState.portCallback.f8c = w;
                MI_CpuCopy8(portCallbackMetadataSource, gWirelessPortCallbackMetadataStorage, 6);
                if (portCallbackTailSource != 0) MIi_CpuCopy16(portCallbackTailSource, gWirelessPortCallbackTailStorage, 0x18);
                else MIi_CpuClear16(0, gWirelessPortCallbackTailStorage, 0x18);
                gWirelessDriverState.portCallback.f90 = (aid == 0) ? r8 : r9;
                if (aid != 0) r9 = r8;
                gWirelessDriverState.portCallback.f92 = r9;
                r6 = 0;
            loop:
                {
                    gWirelessDriverState.portCallback.portIndex = r6;
                    if (callbackState->portCallbacks[r6] != 0) {
                        gWirelessDriverState.portCallback.callbackArgument = callbackState->portCallbackArguments[r6];
                        callbackState->portCallbacks[r6]((WmFifoCallbackMessageView *)gWirelessPortCallbackHeaderStorage);
                    }
                    r6++;
                    if (r6 < 16) goto loop;
                }
            }
        }
    }
    DC_InvalidateRange(callbackState->fifoReceiveBuffer, 0x100);
    WmClearFifoRecvFlag();
    if (message == (u8 *)callbackState->fifoReceiveBuffer) return;
    *(u16 *)message |= 0x8000;
    DC_StoreRange(message, 0x100);
}

void WmClearFifoRecvFlag(void)
{
    u16 *recvFlagWord = (u16 *)0x27fff96;
    if (*recvFlagWord & 1) {
        *recvFlagWord = *recvFlagWord & ~1;
    }
}

u16 WM_GetAID(void)
{
    u32 interruptState = OS_DisableInterrupts();
    u16 aid;
    if (gWirelessDriverState.systemWork != 0) {
        aid = gWirelessDriverState.systemWork->aid;
    } else {
        aid = 0;
    }
    OS_RestoreInterrupts(interruptState);
    return aid;
}

u16 WM_GetConnectedAIDs(void)
{
    u32 interruptState = OS_DisableInterrupts();
    u32 connectedAidBitmap;
    if (gWirelessDriverState.systemWork != 0) {
        connectedAidBitmap = gWirelessDriverState.systemWork->connectedAidBitmap;
    } else {
        connectedAidBitmap = 0;
    }
    OS_RestoreInterrupts(interruptState);
    return connectedAidBitmap;
}

u16 WMi_GetMPReadyAIDs(void)
{
    u16 mpReadyAids;
    u32 interruptState = OS_DisableInterrupts();
    if (gWirelessDriverState.systemWork == 0) {
        mpReadyAids = 0;
    } else {
        u8 *sharedBuffer = gWirelessDriverState.systemWork->sharedBuffer;
        DC_InvalidateRange(sharedBuffer + 0x86, 2);
        mpReadyAids = *(u16 *)(sharedBuffer + 0x86);
    }
    OS_RestoreInterrupts(interruptState);
    return mpReadyAids;
}
