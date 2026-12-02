#include "task.h"
#include "pad.h"

typedef struct { u16 sessionCounter; u16 pad2; u16 channel; u16 pad6; u16 sendCounter; u16 tgid; s32 lastStepFailed; s32 phaseFrames; s32 phaseDeadline; s32 f18; s32 phase; } G;
typedef struct { s32 updatePending; } H;
typedef struct { u8 p[4]; s32 f4; } Q;
typedef struct { u8 p[0xc]; void (*yieldCallback)(s32); } Self;

/* Declared as its first 8 bytes; the later fields go through the full
   layout G. Accesses past the declared size alias every global, which
   keeps the ROM's store order against gWirelessSelectedParentIndex/d14c/d168. */
typedef struct { u16 sessionCounter; u16 f2; u16 channel; u16 f6; } G8;
extern G8 gWirelessSession;
#define GF (*(G *)&gWirelessSession)
extern s32 gWirelessSelectedParentIndex;
extern s32 gWirelessFoundParentCount;
extern s32 gWirelessConnectionPhaseBlocked;
extern u8 gWirelessSharedData[];
extern u8 gWirelessSendPacket[];
extern s32 gWirelessSharedDataValid[];
extern H gWirelessHandshakeSendUpdatePending;
extern s8 gWirelessHandshakeCancelPollDisabled;
extern s8 gWirelessHandshakeStarted;
extern s8 gWirelessResult;
extern s8 gWirelessSessionDone;
extern s8 gWirelessSessionStartOrExitSelectionStorage;
extern s8 gWirelessMessageToggleStorage;
extern s8 gWirelessMessageToggleCounter;
extern Q *gWirelessUi;

extern u16 WM_GetNextTgid(void);
extern void WH_Initialize(void);
extern void WM_SetIndCallback(void *f);
extern void WH_SetGameGroupId(s32 gameGroupId);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 Wireless_OpenMessageWindow(void *self, s32 messageId);
extern void UiTextPanel_Show(s32 groupSelector, s32 panelId, s32 messageId, s32 verticalSlotIndex);
extern void Wireless_SetCommunicationActive(s32 communicationActive);
extern s32 WH_GetSystemState(void);
extern void WirelessManager_Finalize(void);
extern void Wireless_SetPhase(s32 phase);

extern s32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32 panelId);
extern void UiTextPanel_SetNormalBrightnessById(s32 panelId, s32 normalBrightnessEnabled);
extern s32 Wireless_GetSleepHandshakeState(void);
extern void Obj_SetTextVisibilityById(s32 objectId, s32 visible);
extern void UiObj_SetVisible(s32 object, s32 visibilityValue);
extern s32 Wireless_BeginParentOrScanAttempt(s32 mode);
extern s32 Wireless_PollParentConnection(s32 maxWaitFrames);
extern void Wireless_PollParentHandshakeReady(void);
extern s32 Wireless_PollScanAndConnect(s32 maxWaitFrames);
extern s32 Wireless_HandleError(void);
extern s32 Wireless_StepParentHandshake(s32 a, s32 stageTimeoutFrames);
extern s32 Wireless_StepChildHandshake(s32 a, s32 stageTimeoutFrames);
extern s32 WirelessManager_GetLastError(void);
extern void WirelessManager_Reset(void);
extern void WH_EndScan(void);
extern void WH_End(void);
extern void Wireless_SetSleepHandshakeState(s32 sleepHandshakeState);
extern void UiTextPanel_HideById(s32 panelId);
extern void Obj_CloseAndDestroy(void *self, void *windowIdAddress, s32 flag);
extern void Wireless_HandleIndication(void);
extern void Wireless_UpdateSessionSystemState(TaskRecord *task);
extern void Wireless_UpdateSessionSharingState(TaskRecord *task);

void Wireless_RunSessionTask(Self *self)
{
    s32 messageWindowId;
    s32 attemptMode;
    s32 pressedButtons;
    s32 i;

    GF.tgid = WM_GetNextTgid();
    GF.f18 = 0;
    gWirelessSession.sessionCounter = 0;
    GF.sendCounter = 0;
    gWirelessSelectedParentIndex = -1;
    gWirelessFoundParentCount = 0;
    GF.phase = 0;
    GF.lastStepFailed = 0;
    GF.phaseFrames = 0;
    gWirelessSession.channel = 0;
    gWirelessConnectionPhaseBlocked = 1;
    WH_Initialize();
    WM_SetIndCallback(Wireless_HandleIndication);
    WH_SetGameGroupId(0x400563);
    Task_SetPreCallback((TaskRecord *)self, Wireless_UpdateSessionSystemState);
    Task_SetPostCallback((TaskRecord *)self, Wireless_UpdateSessionSharingState);
    MI_CpuFill8(gWirelessSharedData, 0, 0x40);
    MI_CpuFill8(gWirelessSendPacket, 0, 0x20);
    i = 0;
    goto c0;
b0:
    gWirelessSharedDataValid[i] = 0;
    i++;
c0:
    if (i < 0x10) goto b0;
    gWirelessHandshakeSendUpdatePending.updatePending = 0;
    messageWindowId = Wireless_OpenMessageWindow(self, 0xcb99);
    UiTextPanel_Show(0, 1, 0x23de, 0);
    Wireless_SetCommunicationActive(1);
    self->yieldCallback(1);
    gWirelessHandshakeCancelPollDisabled = 0;
    gWirelessHandshakeStarted = 0;
    attemptMode = 1;
    for (;;) {
        if (WH_GetSystemState() == 8) {
            WirelessManager_Finalize();
            attemptMode = 0;
            Wireless_SetPhase(attemptMode);
            self->yieldCallback(1);
            goto next;
        }
        if (gWirelessHandshakeCancelPollDisabled == 0) {
            pressedButtons = Pad_GetPressed();
            if (Touch_GetFlags() & 2) {
                if (UiTextPanel_GetTouchStateById(1) == 3) pressedButtons = 2;
            }
            if (pressedButtons & 2) {
                UiTextPanel_SetNormalBrightnessById(1, 0);
                gWirelessSessionStartOrExitSelectionStorage = 2;
            }
        }
        if (Wireless_GetSleepHandshakeState() == 1) {
            UiTextPanel_SetNormalBrightnessById(1, 0);
            gWirelessSessionStartOrExitSelectionStorage = 2;
        }
        if (gWirelessSessionStartOrExitSelectionStorage == 2) {
            if (gWirelessResult != 6 && gWirelessResult != 5 && gWirelessResult != 4) {
                UiTextPanel_SetNormalBrightnessById(1, 0);
                gWirelessResult = 2;
            }
            break;
        } else if (gWirelessHandshakeStarted == 0 && GF.sendCounter >= 0x960) {
            gWirelessResult = 3;
            UiTextPanel_SetNormalBrightnessById(1, 0);
            break;
        }
        gWirelessMessageToggleCounter++;
        if (gWirelessMessageToggleCounter >= 0x2d) {
            gWirelessMessageToggleStorage = (gWirelessMessageToggleStorage + 1) & 1;
            gWirelessMessageToggleCounter = 0;
        }
        Obj_SetTextVisibilityById(messageWindowId, (u8)gWirelessMessageToggleStorage);
        if (WH_GetSystemState() == 3) {
            self->yieldCallback(1);
            goto next;
        }
        if (gWirelessConnectionPhaseBlocked == 1 && GF.phase != 3) {
            self->yieldCallback(1);
            goto next;
        }
        switch (GF.phase) {
        case 0:
            UiObj_SetVisible(gWirelessUi->f4, 1);
            Wireless_BeginParentOrScanAttempt(attemptMode);
            break;
        case 1:
            attemptMode = Wireless_PollParentConnection(GF.phaseDeadline);
            break;
        case 2:
            Wireless_PollParentHandshakeReady();
            break;
        case 3:
            attemptMode = Wireless_PollScanAndConnect(GF.phaseDeadline);
            break;
        case 4:
            if (Wireless_HandleError() != 0) gWirelessSessionStartOrExitSelectionStorage = 2;
            attemptMode = (attemptMode + 1) & 1;
            break;
        case 5:
            attemptMode = Wireless_StepParentHandshake(0xb4, 0xf0);
            if (gWirelessResult != 1) goto join;
            goto done;
        case 6:
            attemptMode = Wireless_StepChildHandshake(0x78, 0xf0);
            if (gWirelessResult == 1) goto done;
            break;
        }
    join:
        self->yieldCallback(1);
    next:
        gWirelessSession.sessionCounter++;
    }
done:
    if (WirelessManager_GetLastError() == 0x14 || WirelessManager_GetLastError() == 0xc) {
        gWirelessResult = 5;
    }
    if (WH_GetSystemState() == 9 || WH_GetSystemState() == 10) {
        WirelessManager_Reset();
        for (;;) { if (WH_GetSystemState() == 1) break; self->yieldCallback(1); }
    }
    Task_SetPreCallback((TaskRecord *)self, 0);
    Task_SetPostCallback((TaskRecord *)self, 0);
    if (WH_GetSystemState() == 2) WH_EndScan();
    WirelessManager_Finalize();
    for (;;) { if (WH_GetSystemState() == 1) break; self->yieldCallback(1); }
    WH_End();
    if (Wireless_GetSleepHandshakeState() != 0) {
        gWirelessResult = 6;
        Wireless_SetSleepHandshakeState(2);
        self->yieldCallback(1);
        Wireless_SetSleepHandshakeState(0);
    }
    Wireless_SetCommunicationActive(0);
    UiObj_SetVisible(gWirelessUi->f4, 0);
    UiTextPanel_HideById(1);
    Obj_CloseAndDestroy(self, &messageWindowId, 0);
    gWirelessSessionDone = 1;
    for (;;) self->yieldCallback(1);
}
