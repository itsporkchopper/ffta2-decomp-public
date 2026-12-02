#include "types.h"

// linker-alias: gWirelessSessionStartOrExitSelectionStorage gWirelessOverlayStatusBytes 3 .bss
typedef struct {
    u8 unknown[0xc];
    void (*yieldCallback)(s32);
} WirelessOverlayTask;

typedef struct {
    s8 overlayRunning;
    s8 communicationActive;
    s8 overlayResult;
    s8 pendingCommand;
    s8 sleepHandshakeState;
} WirelessOverlayStatus;

WirelessOverlayStatus gWirelessOverlayStatusBytes;

s32 Wireless_GetSleepHandshakeState(void);

extern char abs_0000000d[];
extern s32 EventScript_GetOverlayLoadHandshakeState(void);
extern void EventScript_SetOverlayLoadHandshakeState(s32 handshakeState);
extern void Overlay_LoadSlot(s32 overlayId);
extern s32 Wireless_Main(WirelessOverlayTask *self);
extern void Overlay_UnloadCurrent(void);
extern void Wireless_BuildSendPacket(void);

void Wireless_SetCommunicationActive(u8 communicationActive)
{
    gWirelessOverlayStatusBytes.communicationActive = communicationActive;
}

s32 Wireless_IsCommunicationActive(void)
{
    return gWirelessOverlayStatusBytes.communicationActive;
}

void Wireless_SetSleepHandshakeState(s8 sleepHandshakeState)
{
    gWirelessOverlayStatusBytes.sleepHandshakeState = sleepHandshakeState;
}

void Wireless_RequestSleepDisconnect(void)
{
    if (gWirelessOverlayStatusBytes.sleepHandshakeState == 0) gWirelessOverlayStatusBytes.sleepHandshakeState = 1;
}

void Wireless_MarkSleepResume(void)
{
    Wireless_SetSleepHandshakeState(3);
}

BOOL Wireless_IsSleepDisconnectAcknowledged(void)
{
    return Wireless_GetSleepHandshakeState() == 2;
}

s32 Wireless_GetSleepHandshakeState(void)
{
    return gWirelessOverlayStatusBytes.sleepHandshakeState;
}

void Wireless_RunOverlayTask(WirelessOverlayTask *task)
{
    s32 one;
    gWirelessOverlayStatusBytes.pendingCommand = 0;
    gWirelessOverlayStatusBytes.overlayRunning = 1;
    gWirelessOverlayStatusBytes.overlayResult = 0;
    one = 1;
    for (;;) {
        if (EventScript_GetOverlayLoadHandshakeState() == 1) break;
        task->yieldCallback(one);
    }
    EventScript_SetOverlayLoadHandshakeState(2);
    Overlay_LoadSlot((s32)abs_0000000d);
    gWirelessOverlayStatusBytes.overlayResult = Wireless_Main(task);
    gWirelessOverlayStatusBytes.overlayRunning = 0;
    Overlay_UnloadCurrent();
    for (;;) {
        one = 1;
        task->yieldCallback(one);
    }
}

void Wireless_TryBuildSendPacket(void)
{
    if (gWirelessOverlayStatusBytes.communicationActive == 0) return;
    Wireless_BuildSendPacket();
}

void Wireless_RequestOverlayCommand(s32 command)
{
    if (gWirelessOverlayStatusBytes.overlayRunning == 0) {
        gWirelessOverlayStatusBytes.overlayResult = -1;
        return;
    }
    if (gWirelessOverlayStatusBytes.pendingCommand != 0) {
        gWirelessOverlayStatusBytes.overlayResult = -1;
    } else {
        gWirelessOverlayStatusBytes.pendingCommand = command;
    }
}

s32 Wireless_GetOverlayResult(void)
{
    return gWirelessOverlayStatusBytes.overlayResult;
}
