#include "types.h"

typedef struct { u16 f0; u16 pad2; u16 f4; u16 pad6; u16 f8; u16 fa; s32 fc; s32 f10; s32 f14; s32 f18; s32 f1c; } G;
typedef struct { s32 f0; } H;
typedef struct { u8 p[4]; s32 f4; } Q;
typedef struct { u8 p[0xc]; void (*cb)(s32); } Self;

/* Declared as its first 8 bytes; the later fields go through the full
   layout G. Accesses past the declared size alias every global, which
   keeps the ROM's store order against gWirelessSelectedParentIndex/d14c/d168. */
typedef struct { u16 f0; u16 f2; u16 f4; u16 f6; } G8;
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
extern void WH_SetGameGroupId(s32 a);
extern void Task_SetPreCallback(void *self, void *f);
extern void Task_SetPostCallback(void *self, void *f);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 Wireless_OpenMessageWindow(void *self, s32 id);
extern void UiTextPanel_Show(s32 a, s32 b, s32 c, s32 d);
extern void Wireless_SetCommunicationActive(s32 a);
extern s32 WH_GetSystemState(void);
extern void WirelessManager_Finalize(void);
extern void Wireless_SetPhase(s32 a);
extern s32 Pad_GetPressed(void);
extern s32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32 a);
extern void UiTextPanel_SetNormalBrightnessById(s32 a, s32 b);
extern s32 Wireless_GetSleepHandshakeState(void);
extern void Obj_SetTextVisibilityById(s32 a, s32 b);
extern void UiObj_SetVisible(s32 a, s32 b);
extern s32 Wireless_BeginParentOrScanAttempt(s32 a);
extern s32 Wireless_PollParentConnection(s32 a);
extern void Wireless_PollParentHandshakeReady(void);
extern s32 Wireless_PollScanAndConnect(s32 a);
extern s32 Wireless_HandleError(void);
extern s32 Wireless_StepParentHandshake(s32 a, s32 b);
extern s32 Wireless_StepChildHandshake(s32 a, s32 b);
extern s32 WirelessManager_GetLastError(void);
extern void WirelessManager_Reset(void);
extern void WH_EndScan(void);
extern void WH_End(void);
extern void Wireless_SetSleepHandshakeState(s32 a);
extern void UiTextPanel_HideById(s32 a);
extern void Obj_CloseAndDestroy(void *self, void *p, s32 c);
extern void Wireless_HandleIndication(void);
extern void Wireless_UpdateSessionSystemState(void);
extern void Wireless_UpdateSessionSharingState(void);

void Wireless_RunSessionTask(Self *self)
{
    s32 h;
    s32 r7;
    s32 r8;
    s32 i;

    GF.fa = WM_GetNextTgid();
    GF.f18 = 0;
    gWirelessSession.f0 = 0;
    GF.f8 = 0;
    gWirelessSelectedParentIndex = -1;
    gWirelessFoundParentCount = 0;
    GF.f1c = 0;
    GF.fc = 0;
    GF.f10 = 0;
    gWirelessSession.f4 = 0;
    gWirelessConnectionPhaseBlocked = 1;
    WH_Initialize();
    WM_SetIndCallback(Wireless_HandleIndication);
    WH_SetGameGroupId(0x400563);
    Task_SetPreCallback(self, Wireless_UpdateSessionSystemState);
    Task_SetPostCallback(self, Wireless_UpdateSessionSharingState);
    MI_CpuFill8(gWirelessSharedData, 0, 0x40);
    MI_CpuFill8(gWirelessSendPacket, 0, 0x20);
    i = 0;
    goto c0;
b0:
    gWirelessSharedDataValid[i] = 0;
    i++;
c0:
    if (i < 0x10) goto b0;
    gWirelessHandshakeSendUpdatePending.f0 = 0;
    h = Wireless_OpenMessageWindow(self, 0xcb99);
    UiTextPanel_Show(0, 1, 0x23de, 0);
    Wireless_SetCommunicationActive(1);
    self->cb(1);
    gWirelessHandshakeCancelPollDisabled = 0;
    gWirelessHandshakeStarted = 0;
    r7 = 1;
    for (;;) {
        if (WH_GetSystemState() == 8) {
            WirelessManager_Finalize();
            r7 = 0;
            Wireless_SetPhase(r7);
            self->cb(1);
            goto next;
        }
        if (gWirelessHandshakeCancelPollDisabled == 0) {
            r8 = Pad_GetPressed();
            if (Touch_GetFlags() & 2) {
                if (UiTextPanel_GetTouchStateById(1) == 3) r8 = 2;
            }
            if (r8 & 2) {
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
        } else if (gWirelessHandshakeStarted == 0 && GF.f8 >= 0x960) {
            gWirelessResult = 3;
            UiTextPanel_SetNormalBrightnessById(1, 0);
            break;
        }
        gWirelessMessageToggleCounter++;
        if (gWirelessMessageToggleCounter >= 0x2d) {
            gWirelessMessageToggleStorage = (gWirelessMessageToggleStorage + 1) & 1;
            gWirelessMessageToggleCounter = 0;
        }
        Obj_SetTextVisibilityById(h, (u8)gWirelessMessageToggleStorage);
        if (WH_GetSystemState() == 3) {
            self->cb(1);
            goto next;
        }
        if (gWirelessConnectionPhaseBlocked == 1 && GF.f1c != 3) {
            self->cb(1);
            goto next;
        }
        switch (GF.f1c) {
        case 0:
            UiObj_SetVisible(gWirelessUi->f4, 1);
            Wireless_BeginParentOrScanAttempt(r7);
            break;
        case 1:
            r7 = Wireless_PollParentConnection(GF.f14);
            break;
        case 2:
            Wireless_PollParentHandshakeReady();
            break;
        case 3:
            r7 = Wireless_PollScanAndConnect(GF.f14);
            break;
        case 4:
            if (Wireless_HandleError() != 0) gWirelessSessionStartOrExitSelectionStorage = 2;
            r7 = (r7 + 1) & 1;
            break;
        case 5:
            r7 = Wireless_StepParentHandshake(0xb4, 0xf0);
            if (gWirelessResult != 1) goto join;
            goto done;
        case 6:
            r7 = Wireless_StepChildHandshake(0x78, 0xf0);
            if (gWirelessResult == 1) goto done;
            break;
        }
    join:
        self->cb(1);
    next:
        gWirelessSession.f0++;
    }
done:
    if (WirelessManager_GetLastError() == 0x14 || WirelessManager_GetLastError() == 0xc) {
        gWirelessResult = 5;
    }
    if (WH_GetSystemState() == 9 || WH_GetSystemState() == 10) {
        WirelessManager_Reset();
        for (;;) { if (WH_GetSystemState() == 1) break; self->cb(1); }
    }
    Task_SetPreCallback(self, 0);
    Task_SetPostCallback(self, 0);
    if (WH_GetSystemState() == 2) WH_EndScan();
    WirelessManager_Finalize();
    for (;;) { if (WH_GetSystemState() == 1) break; self->cb(1); }
    WH_End();
    if (Wireless_GetSleepHandshakeState() != 0) {
        gWirelessResult = 6;
        Wireless_SetSleepHandshakeState(2);
        self->cb(1);
        Wireless_SetSleepHandshakeState(0);
    }
    Wireless_SetCommunicationActive(0);
    UiObj_SetVisible(gWirelessUi->f4, 0);
    UiTextPanel_HideById(1);
    Obj_CloseAndDestroy(self, &h, 0);
    gWirelessSessionDone = 1;
    for (;;) self->cb(1);
}
