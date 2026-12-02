#include "types.h"

typedef struct {
    u16 type;
    u16 f2;
    u16 portEventCode;
    u16 portIndex;
    u32 f8;
    u32 fc;
    u16 f10;
    u16 f12;
    u8 macAddress[6];
    u16 f1a;
    u32 callbackArgument;
    u16 aid;
    u16 connectedAidBitmap;
    u8 pad24[0x20];
} PortCallbackRecord;

typedef struct {
    u8 pad[0xcc];
    void (*portCallbacks[16])(PortCallbackRecord *);
    u32 portCallbackArguments[16];
} SystemWorkPortView;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 v);
extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern void OS_GetMacAddress(void *p);
extern s32 WMi_CheckInitialized(void);
extern SystemWorkPortView *WMi_GetSystemWork(void);
extern u16 WM_GetConnectedAIDs(void);
extern u16 WM_GetAID(void);

s32 WM_SetPortCallback(u32 port, void (*callback)(PortCallbackRecord *), u32 callbackArgument)
{
    PortCallbackRecord notification;
    u32 savedInterrupts;
    s32 result;
    SystemWorkPortView *systemWork;
    if (callback != 0) {
        MI_CpuFill8(&notification, 0, 0x44);
        notification.type = 0x82;
        notification.f2 = 0;
        notification.portEventCode = 0x19;
        notification.portIndex = port;
        notification.f8 = 0;
        notification.fc = 0;
        notification.f10 = 0;
        notification.f1a = 0xffff;
        notification.callbackArgument = callbackArgument;
        notification.f12 = 0;
        OS_GetMacAddress(&notification.macAddress);
    }
    savedInterrupts = OS_DisableInterrupts();
    result = WMi_CheckInitialized();
    if (result != 0) {
        OS_RestoreInterrupts(savedInterrupts);
        return result;
    }
    systemWork = WMi_GetSystemWork();
    systemWork->portCallbacks[port] = callback;
    systemWork->portCallbackArguments[port] = callbackArgument;
    if (callback != 0) {
        notification.connectedAidBitmap = WM_GetConnectedAIDs();
        notification.aid = WM_GetAID();
        callback(&notification);
    }
    OS_RestoreInterrupts(savedInterrupts);
    return 0;
}
