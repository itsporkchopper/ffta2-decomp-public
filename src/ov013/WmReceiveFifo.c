#include "types.h"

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

typedef struct {
    u8 pad0[4];
    u8 *sharedBuffer;
    u8 pad8[8];
    WmFifoCallbackMessageView *fifoReceiveBuffer;
    u16 f14;
    u16 f16;
    WmFifoCallback commandCallbacks[0x2c];
    WmFifoCallback indicationCallback;
    WmFifoCallback portCallbacks[16];
    u32 portCallbackArguments[16];
    u32 f14c;
    u16 f150;
} WmFifoCallbackStateView;

typedef struct {
    u16 flag;
    u16 pad;
    WmFifoCallbackStateView *callbackState;
    u8 pad8[0x48];
    u16 callbackType, f52, portEventCode, portIndex;
    u32 f58, f5c;
    u16 f60, f62;
    u8 portCallbackMetadata[6];
    u16 f6a;
    u32 callbackArgument;
    u16 f70, f72;
    u8 portCallbackTail[0x18];
    u16 f8c;
    u16 pad8e;
    u16 f90, f92;
} WmFifoDriverStateView;

extern void DC_InvalidateRange(void *address, u32 byteCount);
extern void DC_StoreRange(void *address, u32 byteCount);
extern void OS_Terminate(void);
extern void MI_CpuFill8(void *destination, s32 fillValue, u32 byteCount);
extern void MI_CpuCopy8(void *src, void *dst, u32 byteCount);
extern void MIi_CpuCopy16(void *source, void *destination, s32 byteCount);
extern void MIi_CpuClear16(void *fillValue, void *destination, s32 byteCount);
extern void WM_Finish(void);
extern void WmClearFifoRecvFlag(void);
extern WmFifoDriverStateView gWirelessDriverState;
extern u8 gWirelessPortCallbackHeaderStorage[];
extern u8 gWirelessPortCallbackMetadataStorage[];
extern u8 gWirelessPortCallbackTailStorage[];

void WmReceiveFifo(void *unused, u8 *message, s32 fifoError)
{
    WmFifoCallbackStateView *callbackState = gWirelessDriverState.callbackState;
    u32 commandId;
    u16 portEventCode;
    u16 r6;
    u16 r7;
    u16 w;
    u8 *portCallbackTailSource;
    u8 *portCallbackMetadataSource;
    u16 r8;
    u16 r9;
    if (fifoError != 0) return;
    DC_InvalidateRange(callbackState->fifoReceiveBuffer, 0x100);
    if (callbackState->f16 == 0) DC_InvalidateRange(callbackState->sharedBuffer, 0x800);
    if (message != (u8 *)callbackState->fifoReceiveBuffer) DC_InvalidateRange(message, 0x100);
    if (*(u16 *)message >= 0x2c) {
        if (*(u16 *)message == 0x80) {
            if (*(u16 *)(message + 2) == 0x13) OS_Terminate();
            if (callbackState->indicationCallback != 0) callbackState->indicationCallback((WmFifoCallbackMessageView *)message);
        } else if (*(u16 *)message == 0x82) {
            if (callbackState->portCallbacks[*(u16 *)(message + 6)] != 0) {
                *(u32 *)(message + 0x1c) = callbackState->portCallbackArguments[*(u16 *)(message + 6)];
                *(u16 *)(message + 0x22) = callbackState->f14c;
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
            if (gWirelessDriverState.flag == 0) return;
        }
        if (*(u16 *)message == 8 || *(u16 *)message == 0xc) {
            if (*(u16 *)message == 8) {
                portCallbackMetadataSource = message + 0xa;
                portEventCode = *(u16 *)(message + 8);
                r6 = *(u16 *)(message + 0x10);
                w = *(u16 *)(message + 0x12);
                portCallbackTailSource = message + 0x14;
                r7 = 0;
                r8 = *(u16 *)(message + 0x2c);
                r9 = *(u16 *)(message + 0x2e);
            } else if (*(u16 *)message == 0xc) {
                portEventCode = *(u16 *)(message + 8);
                r7 = *(u16 *)(message + 0xa);
                w = *(u16 *)(message + 0xc);
                portCallbackTailSource = (u8 *)(r6 = 0);
                portCallbackMetadataSource = message + 0x10;
                r8 = *(u16 *)(message + 0x16);
                r9 = *(u16 *)(message + 0x18);
            }
            if (portEventCode == 7 || portEventCode == 9 || portEventCode == 0x1a) {
                if (portEventCode == 7) callbackState->f14c = callbackState->f14c | (1 << r6);
                else callbackState->f14c = callbackState->f14c & ~(1 << r6);
                callbackState->f150 = r7;
                MI_CpuFill8(gWirelessPortCallbackHeaderStorage, 0, 0x44);
                gWirelessDriverState.callbackType = 0x82;
                gWirelessDriverState.f52 = 0;
                gWirelessDriverState.portEventCode = portEventCode;
                gWirelessDriverState.f58 = 0;
                gWirelessDriverState.f5c = 0;
                gWirelessDriverState.f60 = 0;
                gWirelessDriverState.f62 = r6;
                gWirelessDriverState.f70 = r7;
                gWirelessDriverState.f72 = callbackState->f14c;
                gWirelessDriverState.f6a = 0xffff;
                gWirelessDriverState.f8c = w;
                MI_CpuCopy8(portCallbackMetadataSource, gWirelessPortCallbackMetadataStorage, 6);
                if (portCallbackTailSource != 0) MIi_CpuCopy16(portCallbackTailSource, gWirelessPortCallbackTailStorage, 0x18);
                else MIi_CpuClear16(0, gWirelessPortCallbackTailStorage, 0x18);
                gWirelessDriverState.f90 = (r7 == 0) ? r8 : r9;
                if (r7 != 0) r9 = r8;
                gWirelessDriverState.f92 = r9;
                r6 = 0;
            loop:
                {
                    gWirelessDriverState.portIndex = r6;
                    if (callbackState->portCallbacks[r6] != 0) {
                        gWirelessDriverState.callbackArgument = callbackState->portCallbackArguments[r6];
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
