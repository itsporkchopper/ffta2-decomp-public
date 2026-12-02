#include "task.h"
#include "wireless_found_parents.h"
#include "wireless_session.h"

/* A WM indication callback argument. */
typedef struct {
    u8 prefix[4];
    u16 code;
} WirelessIndication;

/* The original instruction scheduling uses the wider handshake view.
   The backing record ends at 0x10, after the highest accessed field. */
typedef struct {
    s32 updatePending;
    u8 p4[4];
    u16 sessionCounterStamp;
    u8 pa[2];
    u8 stage;
    u8 tail[7];
} WirelessHandshakeSendState;

typedef struct {
    u8 pad[0x15];
    u8 participantCount;
    u16 updateCount;
} WirelessUserGameInfo;

typedef struct {
    s32 sizeMode, verticalAnchorMode, transitionMode, frameStyle;
    s16 xPlacementOperand, yPlacementOperand;
    s32 f14, titleSelector, revealDelayMode;
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
} WirelessMessageWindowParams;

extern WirelessHandshakeSendState gWirelessHandshakeSendUpdatePending;
s32 gWirelessSelectedParentIndex;
s32 gWirelessConnectionPhaseBlocked;
WirelessUserGameInfo gWirelessUserGameInfo; /* 0x18-byte WM_SetGameInfo payload */
s32 gWirelessFoundParentCount;

typedef char WirelessHandshakeSendStateSizeCheck[(sizeof(WirelessHandshakeSendState) == 0x14) ? 1 : -1];

/* Declared without a bound: the handshake steps keep their original
   schedule only with this declaration. */
extern WirelessSessionState gWirelessSession[];
extern u8 gWirelessFoundParentBssidByte0[];
extern u8 gWirelessFoundParentBssidByte1[];
extern u8 gWirelessFoundParentBssidByte2[];
extern u8 gWirelessFoundParentBssidByte3[];
extern u8 gWirelessFoundParentBssidByte4[];
extern u8 gWirelessFoundParentBssidByte5[];
extern u8 gWirelessScanCallbackStack[];
const u16 gWirelessBroadcastBssid[4] = { 0xffff, 0xffff, 0xffff, 0 };
extern WirelessPacket gWirelessSendPacket;
extern WirelessPacket gWirelessSharedData[];
extern s32 gWirelessSharedDataValid[];
extern WirelessPacket *gWirelessHandshakeChildData;
extern WirelessPacket *gWirelessHandshakeParentData;
extern s8 gWirelessHandshakeStarted;
extern s8 gWirelessHandshakeCancelPollDisabled;
extern char gWirelessSendPacketName[];
extern s32 gWirelessLastSysState;
extern s32 gWirelessPhaseSnapshot;
extern s8 gWirelessMessageToggleStorage;
extern s8 gWirelessMessageToggleCounter;

extern u16 WH_GetBitmap(void);
extern u32 MATH_CountPopulation(u32 bitmap);
extern s32 WM_SetGameInfo(s32 callbackAddress, void *gameInfo, u32 gameInfoLength, u32 gameGroupId, u16 tgid, u8 flag);
extern s32 Thread_CallWithTemporaryStack(void *callback, u32 *stackBase, u32 stackBytes, u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void WH_StartMeasureChannel(void);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void MI_CpuCopy8(void *a, void *b, s32 n);
extern s32 WH_ParentConnect(u32 mode, u16 tgid, u16 channel);
extern u32 Rand_NextU32(s32 a);
extern s32 WH_StartScan(u32 callbackAddress, u16 *bssid, u16 mode);
extern void WirelessManager_Finalize(void);
extern s32 WH_GetSystemState(void);
extern void WH_EndScan(void);
extern s32 WH_ChildConnect(u32 mode, void *parentRecord);
extern s32 WirelessManager_GetLastError(void);
extern s32 WirelessManager_StepDataSharing(void *a);
extern void *WH_GetSharedDataAdr(s32 i);
extern s32 WH_GetLinkLevel(void);
extern u16 WH_GetMeasureChannel(void);
extern void Msg_CopyRecord(u16 messageId, void *recordOut);
extern void Obj_SetWindowFrameColorPreset(s32 objectId, s32 i);
extern void Obj_RequestOpenById(s32 objectId);
extern s32 Obj_GetStateById(s32 windowId);
extern s32 Obj_CreateMessageWindow(WirelessMessageWindowParams *windowParameters, void *textInput);

void Wireless_HandleIndication(WirelessIndication *indication)
{
    if (indication->code == 0x10) {
        gWirelessSession[0].f18 = 2;
    }
}

void Wireless_SetPhase(u32 phase)
{
    if (gWirelessSession[0].phase == phase) return;
    gWirelessSession[0].phase = phase;
    gWirelessSession[0].phaseFrames = 0;
    gWirelessSession[0].waitCounter = 0;
    gWirelessSession[0].handshakeStep = 0;
}

void Wireless_NoOpGameInfoCallback(void)
{
}

void Wireless_UpdateGameInfo(s32 active)
{
    gWirelessUserGameInfo.updateCount++;
    gWirelessUserGameInfo.participantCount = MATH_CountPopulation(WH_GetBitmap()) - 1;
    WM_SetGameInfo((s32)Wireless_NoOpGameInfoCallback, &gWirelessUserGameInfo, 0x18, 0x400563, gWirelessSession[0].tgid, active != 0);
}

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
void Wireless_AddFoundParent(WirelessFoundParentRecord *foundParent)
{
    signed long i;
    s32 m4;
    s32 m3;
    s32 m2;
    s32 m1;
    s32 m0;
    u8 c;
    i = 0;
    goto cond;
body:
    m4 = 0; m3 = 0; m2 = 0; m1 = 0; m0 = 0;
    if ((c = gWirelessFoundParentBssidByte0[i * 0xc0], c == foundParent->bssid[0]) && (c = gWirelessFoundParentBssidByte1[i * 0xc0], c == foundParent->bssid[1])) m0 = 1;
    if (m0) { if ((c = gWirelessFoundParentBssidByte2[i * 0xc0], c == foundParent->bssid[2])) m1 = 1; }
    if (m1) { if ((c = gWirelessFoundParentBssidByte3[i * 0xc0], c == foundParent->bssid[3])) m2 = 1; }
    if (m2) { if ((c = gWirelessFoundParentBssidByte4[i * 0xc0], c == foundParent->bssid[4])) m3 = 1; }
    if (m3) { if ((c = gWirelessFoundParentBssidByte5[i * 0xc0], c == foundParent->bssid[5])) m4 = 1; }
    if (m4) goto done;
    i++;
cond:
    if (i < gWirelessFoundParentCount) goto body;
done:
    if (i < gWirelessFoundParentCount) return;
    gWirelessSelectedParentIndex = 0;
    gWirelessFoundParents[gWirelessFoundParentCount] = *foundParent;
    gWirelessFoundParentCount++;
}
#pragma opt_loop_invariants reset
#pragma opt_strength_reduction reset

void Wireless_OnParentFound(WirelessFoundParentRecord *foundParent)
{
    Thread_CallWithTemporaryStack(Wireless_AddFoundParent, (u32 *)gWirelessScanCallbackStack, 0x4000, (u32)foundParent, 0, 0, 0);
}

#pragma opt_propagation off
void Wireless_BeginParentOrScanAttempt(s32 mode)
{
    switch (mode) {
    case 0:
    {
        if (gWirelessSession[0].channel == 0) {
            WH_StartMeasureChannel();
        } else {
            gWirelessSession[0].tgid++;
            Wireless_UpdateGameInfo(1);
            MI_CpuFill8(gWirelessFoundParents, 0, sizeof(gWirelessFoundParents));
            WH_ParentConnect(4, gWirelessSession[0].tgid, gWirelessSession[0].channel);
        }
        gWirelessSession[0].phaseDeadline = Rand_NextU32(0) % 30 + 0xf0;
        Wireless_SetPhase(1);
    }
        break;
    case 1:
    {
        s32 z = 0;
        s32 m = z - 1;
        s32 *p = &gWirelessFoundParentCount;
        s32 *q = &gWirelessSelectedParentIndex;
        *p = z; *q = m;
        WH_StartScan((u32)Wireless_OnParentFound, (u16 *)gWirelessBroadcastBssid, z);
        gWirelessSession[0].phaseDeadline = Rand_NextU32(0) % 30 + 0xb4;
        Wireless_SetPhase(3);
    }
        break;
    }
}
#pragma opt_propagation reset

WirelessPacket *Wireless_GetSendPacket(void)
{
    return &gWirelessSendPacket;
}

WirelessPacket *Wireless_GetSharedData(s32 i)
{
    return &gWirelessSharedData[i];
}

s32 Wireless_PollParentConnection(s32 maxWaitFrames)
{
    u32 connectedBitmap;
    s32 i;
    if (gWirelessSession[0].waitCounter < maxWaitFrames) gWirelessSession[0].waitCounter++;
    Wireless_UpdateGameInfo(1);
    connectedBitmap = WH_GetBitmap();
    i = 1;
    goto cond;
body:
    if (connectedBitmap & (1 << i)) {
        Wireless_SetPhase(5);
        return 0;
    }
    i++;
cond:
    if (i < 2) goto body;
    if (gWirelessSession[0].waitCounter < maxWaitFrames) return 0;
    WirelessManager_Finalize();
    Wireless_SetPhase(0);
    return 1;
}

void Wireless_PollParentHandshakeReady(void)
{
    if (Wireless_GetSharedData(0)->a == 1) {
        Wireless_SetPhase(6);
    }
}

#pragma opt_propagation off
s32 Wireless_PollScanAndConnect(s32 maxWaitFrames)
{
    if (gWirelessSession[0].waitCounter < maxWaitFrames) {
        s32 connectionBlocked = gWirelessConnectionPhaseBlocked;
        gWirelessSession[0].waitCounter++;
        if (connectionBlocked != 0) return 0;
    }
    if (gWirelessConnectionPhaseBlocked != 0) {
        if (WH_GetSystemState() == 2) WH_EndScan();
fin:
        WirelessManager_Finalize();
        Wireless_SetPhase(0);
        return 0;
    }
    if (WH_GetSystemState() == 2) {
        WH_EndScan();
        return 1;
    }
    if (WH_GetSystemState() == 1) {
        s32 i = gWirelessSelectedParentIndex;
        if (i < 0) goto fin;
        WH_ChildConnect(5, &gWirelessFoundParents[i]);
        Wireless_SetPhase(2);
        return 1;
    }
    return 0;
}
#pragma opt_propagation reset

s32 Wireless_HandleError(void)
{
    s32 errorReported = 0;
    if (gWirelessSession[0].phaseFrames == 0) {
        if (WirelessManager_GetLastError() == 0xc) {
            gWirelessResult = 4;
            errorReported = 1;
        }
        if (WirelessManager_GetLastError() == 0x14) {
            gWirelessResult = 5;
            errorReported = 1;
        }
        WirelessManager_GetLastError();
        WirelessManager_GetLastError();
    }
    WirelessManager_Finalize();
    Wireless_SetPhase(0);
    return errorReported;
}

WirelessPacket *Wireless_FindChildSharedData(void)
{
    WirelessPacket *childData = 0;
    s32 i = 1;
    goto cond;
body:
    if (gWirelessSharedDataValid[i] != 0) {
        childData = Wireless_GetSharedData(i);
    }
    i++;
cond:
    if (i < 0x10) goto body;
    return childData;
}

WirelessPacket *Wireless_GetParentSharedData(void)
{
    return Wireless_GetSharedData(0);
}

s32 Wireless_StepParentHandshake(s32 a, s32 stageTimeoutFrames)
{
    switch (gWirelessSession[0].handshakeStep) {
    case 0:
        *(volatile s8 *)&gWirelessHandshakeStarted = 1;
        gWirelessHandshakeSendUpdatePending.sessionCounterStamp = ((volatile WirelessSessionState *)&gWirelessSession)->sessionCounter;
        gWirelessHandshakeSendUpdatePending.stage = 0;
        ((volatile WirelessHandshakeSendState *)&gWirelessHandshakeSendUpdatePending)->updatePending = 1;
        gWirelessSession[0].handshakeStep++;
        gWirelessSession[0].phaseDeadline = a + Rand_NextU32(0) % 30;
        gWirelessHandshakeChildData = 0;
    case 1:
    {
        s32 phaseDeadline = gWirelessSession[0].phaseDeadline;
        if (gWirelessSession[0].waitCounter < phaseDeadline) gWirelessSession[0].waitCounter++;
        if (gWirelessSession[0].waitCounter < phaseDeadline) {
            WirelessPacket *childData = Wireless_FindChildSharedData();
            gWirelessHandshakeChildData = childData;
            if (childData == 0) break;
            gWirelessHandshakeSendUpdatePending.sessionCounterStamp = ((volatile WirelessSessionState *)&gWirelessSession)->sessionCounter;
            gWirelessHandshakeSendUpdatePending.stage = 1;
            ((volatile WirelessHandshakeSendState *)&gWirelessHandshakeSendUpdatePending)->updatePending = 1;
            gWirelessSession[0].handshakeStep = ((volatile WirelessSessionState *)&gWirelessSession)->handshakeStep + 1;
            gWirelessSession[0].waitCounter = 0;
        } else {
            gWirelessSession[0].handshakeStep = 0x400;
        }
        break;
    }
    case 2:
        if (gWirelessSession[0].waitCounter < stageTimeoutFrames) gWirelessSession[0].waitCounter++;
        if (gWirelessSession[0].waitCounter < stageTimeoutFrames) {
            if (gWirelessHandshakeChildData->handshakeStage == 1) {
                gWirelessHandshakeSendUpdatePending.sessionCounterStamp = ((volatile WirelessSessionState *)&gWirelessSession)->sessionCounter;
                gWirelessHandshakeSendUpdatePending.stage = 2;
                ((volatile WirelessHandshakeSendState *)&gWirelessHandshakeSendUpdatePending)->updatePending = 1;
                gWirelessSession[0].handshakeStep = ((volatile WirelessSessionState *)&gWirelessSession)->handshakeStep + 1;
                gWirelessSession[0].waitCounter = 0;
            }
        } else {
            gWirelessSession[0].handshakeStep = 0x800;
        }
        break;
    case 3:
        if (gWirelessSession[0].waitCounter < stageTimeoutFrames) gWirelessSession[0].waitCounter++;
        if (gWirelessSession[0].waitCounter < stageTimeoutFrames) {
            if (gWirelessHandshakeChildData->handshakeStage == 2) {
                gWirelessHandshakeSendUpdatePending.sessionCounterStamp = ((volatile WirelessSessionState *)&gWirelessSession)->sessionCounter;
                gWirelessHandshakeSendUpdatePending.stage = 3;
                ((volatile WirelessHandshakeSendState *)&gWirelessHandshakeSendUpdatePending)->updatePending = 1;
                gWirelessSession[0].handshakeStep = ((volatile WirelessSessionState *)&gWirelessSession)->handshakeStep + 1;
                gWirelessSession[0].waitCounter = 0;
            }
        } else {
            gWirelessSession[0].handshakeStep = 0x800;
        }
        break;
    case 4:
        if (gWirelessSession[0].waitCounter < stageTimeoutFrames) gWirelessSession[0].waitCounter++;
        if (gWirelessSession[0].waitCounter < stageTimeoutFrames) {
            if (gWirelessHandshakeChildData->handshakeStage == 3) {
                gWirelessHandshakeSendUpdatePending.sessionCounterStamp = ((volatile WirelessSessionState *)&gWirelessSession)->sessionCounter;
                gWirelessHandshakeSendUpdatePending.stage = 4;
                ((volatile WirelessHandshakeSendState *)&gWirelessHandshakeSendUpdatePending)->updatePending = 1;
                *(volatile s8 *)&gWirelessHandshakeCancelPollDisabled = 1;
                gWirelessSession[0].handshakeStep = ((volatile WirelessSessionState *)&gWirelessSession)->handshakeStep + 1;
                gWirelessSession[0].waitCounter = 0;
            }
        } else {
            gWirelessSession[0].handshakeStep = 0x800;
        }
        break;
    case 5:
    {
        a = (s32)((u32)stageTimeoutFrames + (u32)(stageTimeoutFrames / 2));
        if (gWirelessSession[0].waitCounter < a) gWirelessSession[0].waitCounter++;
        if (gWirelessSession[0].waitCounter < a) {
            if (gWirelessHandshakeChildData->handshakeStage == 4) {
                gWirelessSession[0].handshakeStep++;
                ((volatile WirelessSessionState *)&gWirelessSession)->waitCounter = 0;
                *(volatile s8 *)&gWirelessResult = 1;
            }
        } else {
            gWirelessSession[0].handshakeStep = 0x800;
        }
        break;
    }
    case 0x800:
        WirelessManager_Finalize();
        gWirelessHandshakeCancelPollDisabled = 0;
        gWirelessHandshakeStarted = 0;
        gWirelessSessionStartOrExitSelectionStorage = 2;
        gWirelessResult = 5;
        return 1;
    case 0x400:
        WirelessManager_Finalize();
        Wireless_SetPhase(0);
        gWirelessHandshakeStarted = 0;
        return 1;
    }
    return 0;
}

s32 Wireless_StepChildHandshake(s32 a, s32 stageTimeoutFrames)
{
    switch (gWirelessSession[0].handshakeStep) {
    case 0:
        *(volatile s8 *)&gWirelessHandshakeStarted = 1;
        gWirelessHandshakeSendUpdatePending.sessionCounterStamp = 0;
        gWirelessHandshakeSendUpdatePending.stage = 0;
        ((volatile WirelessHandshakeSendState *)&gWirelessHandshakeSendUpdatePending)->updatePending = 1;
        gWirelessSession[0].handshakeStep++;
        gWirelessSession[0].phaseDeadline = a + Rand_NextU32(0) % 60;
        gWirelessHandshakeParentData = 0;
    case 1:
    {
        s32 phaseDeadline = gWirelessSession[0].phaseDeadline;
        if (gWirelessSession[0].waitCounter < phaseDeadline) gWirelessSession[0].waitCounter++;
        if (gWirelessSession[0].waitCounter < phaseDeadline) {
            WirelessPacket *parentData = Wireless_GetParentSharedData();
            gWirelessHandshakeParentData = parentData;
            if (parentData == 0) break;
            gWirelessHandshakeSendUpdatePending.sessionCounterStamp = ((volatile WirelessSessionState *)&gWirelessSession)->sessionCounter;
            gWirelessHandshakeSendUpdatePending.stage = 1;
            ((volatile WirelessHandshakeSendState *)&gWirelessHandshakeSendUpdatePending)->updatePending = 1;
            gWirelessSession[0].handshakeStep = ((volatile WirelessSessionState *)&gWirelessSession)->handshakeStep + 1;
            gWirelessSession[0].waitCounter = 0;
        } else {
            gWirelessSession[0].handshakeStep = 0x400;
        }
        break;
    }
    case 2:
        if (gWirelessSession[0].waitCounter < stageTimeoutFrames) gWirelessSession[0].waitCounter++;
        if (gWirelessSession[0].waitCounter < stageTimeoutFrames) {
            if (gWirelessHandshakeParentData->handshakeStage == 1) {
                gWirelessHandshakeSendUpdatePending.sessionCounterStamp = ((volatile WirelessSessionState *)&gWirelessSession)->sessionCounter;
                gWirelessHandshakeSendUpdatePending.stage = 2;
                ((volatile WirelessHandshakeSendState *)&gWirelessHandshakeSendUpdatePending)->updatePending = 1;
                gWirelessSession[0].handshakeStep = ((volatile WirelessSessionState *)&gWirelessSession)->handshakeStep + 1;
                gWirelessSession[0].waitCounter = 0;
            }
        } else {
            gWirelessSession[0].handshakeStep = 0x800;
        }
        break;
    case 3:
        if (gWirelessSession[0].waitCounter < stageTimeoutFrames) gWirelessSession[0].waitCounter++;
        if (gWirelessSession[0].waitCounter < stageTimeoutFrames) {
            if (gWirelessHandshakeParentData->handshakeStage == 2) {
                gWirelessHandshakeSendUpdatePending.sessionCounterStamp = ((volatile WirelessSessionState *)&gWirelessSession)->sessionCounter;
                gWirelessHandshakeSendUpdatePending.stage = 3;
                ((volatile WirelessHandshakeSendState *)&gWirelessHandshakeSendUpdatePending)->updatePending = 1;
                gWirelessSession[0].handshakeStep = ((volatile WirelessSessionState *)&gWirelessSession)->handshakeStep + 1;
                gWirelessSession[0].waitCounter = 0;
            }
        } else {
            gWirelessSession[0].handshakeStep = 0x800;
        }
        break;
    case 4:
        if (gWirelessSession[0].waitCounter < stageTimeoutFrames) gWirelessSession[0].waitCounter++;
        if (gWirelessSession[0].waitCounter < stageTimeoutFrames) {
            if (gWirelessHandshakeParentData->handshakeStage == 3) {
                gWirelessHandshakeSendUpdatePending.sessionCounterStamp = ((volatile WirelessSessionState *)&gWirelessSession)->sessionCounter;
                gWirelessHandshakeSendUpdatePending.stage = 4;
                ((volatile WirelessHandshakeSendState *)&gWirelessHandshakeSendUpdatePending)->updatePending = 1;
                *(volatile s8 *)&gWirelessHandshakeCancelPollDisabled = 1;
                gWirelessSession[0].handshakeStep = ((volatile WirelessSessionState *)&gWirelessSession)->handshakeStep + 1;
                gWirelessSession[0].waitCounter = 0;
            }
        } else {
            gWirelessSession[0].handshakeStep = 0x800;
        }
        break;
    case 5:
    {
        if (gWirelessSession[0].waitCounter < stageTimeoutFrames) gWirelessSession[0].waitCounter++;
        if (gWirelessSession[0].waitCounter < stageTimeoutFrames) {
            if (gWirelessHandshakeParentData->handshakeStage == 4) {
                *(volatile s8 *)&gWirelessHandshakeCancelPollDisabled = 1;
                gWirelessSession[0].handshakeStep = ((volatile WirelessSessionState *)&gWirelessSession)->handshakeStep + 1;
                gWirelessSession[0].waitCounter = 0;
                gWirelessResult = 1;
            }
        } else {
            gWirelessSession[0].handshakeStep = 0x800;
        }
        break;
    }
    case 0x800:
        WirelessManager_Finalize();
        gWirelessHandshakeCancelPollDisabled = 0;
        gWirelessHandshakeStarted = 0;
        gWirelessSessionStartOrExitSelectionStorage = 2;
        gWirelessResult = 5;
        return 0;
    case 0x400:
        WirelessManager_Finalize();
        Wireless_SetPhase(0);
        gWirelessHandshakeStarted = 0;
        return 0;
    }
    return 1;
}

void Wireless_StepDataSharing(void)
{
    u16 i;
    if (WH_GetSystemState() == 5) {
        if (WirelessManager_StepDataSharing(&gWirelessSendPacket) != 0) {
            i = 0;
            goto c1;
        b1:
            {
                void *sharedDataAddress = WH_GetSharedDataAdr(i);
                WirelessPacket *sharedPacket = &gWirelessSharedData[i];
                if (sharedDataAddress != 0) {
                    MI_CpuCopy8(sharedDataAddress, sharedPacket, 0x10);
                    gWirelessSharedDataValid[i] = 1;
                } else {
                    gWirelessSharedDataValid[i] = 0;
                    sharedPacket->linkLevel = 0;
                    sharedPacket->h = 0;
                }
            }
            i++;
        c1:
            if (i < 2) goto b1;
            goto c2;
        b2:
            {
                WirelessPacket *sharedPacket = &gWirelessSharedData[i];
                sharedPacket->linkLevel = 0;
                sharedPacket->h = 0;
                gWirelessSharedDataValid[i] = 0;
            }
            i++;
        c2:
            if (i < 0x10) goto b2;
            gWirelessSession[0].lastStepFailed = 0;
        } else {
            i = 0;
            goto c3;
        b3:
            gWirelessSharedDataValid[i] = 0;
            i++;
        c3:
            if (i < 0x10) goto b3;
            gWirelessSession[0].lastStepFailed = 1;
        }
    } else {
        i = 0;
        goto c4;
    b4:
        gWirelessSharedDataValid[i] = 0;
        i++;
    c4:
        if (i < 0x10) goto b4;
        gWirelessSession[0].lastStepFailed = 0;
    }
}

#pragma opt_propagation off
#pragma opt_strength_reduction off
void Wireless_BuildSendPacket(void)
{
    WirelessPacket *sendPacket;
    s32 i;
    if (gWirelessSession[0].lastStepFailed != 0) return;
    gWirelessSession[0].sendCounter++;
    sendPacket = Wireless_GetSendPacket();
    { u8 fl; fl = gWirelessSession[0].phase == 1 ? 0 : (fl = 0, 1); sendPacket->a = fl; }
    sendPacket->linkLevel = WH_GetLinkLevel();
    sendPacket->h = 0;
    sendPacket->sendCounter = gWirelessSession[0].sendCounter;
    gWirelessUi->linkLevel = WH_GetLinkLevel();
    switch (gWirelessSession[0].phase) {
    case 5:
    case 6:
        if (gWirelessHandshakeSendUpdatePending.updatePending != 0) {
            sendPacket->sessionCounterStamp = gWirelessHandshakeSendUpdatePending.sessionCounterStamp;
            i = 0;
            for (;;) {
                sendPacket->name[i] = gWirelessSendPacketName[i];
                if (((volatile s8 *)gWirelessSendPacketName)[i] == 0) break;
                i++;
            }
            sendPacket->handshakeStage = gWirelessHandshakeSendUpdatePending.stage;
            gWirelessHandshakeSendUpdatePending.updatePending = 0;
        }
        break;
    }
    if (gWirelessSession[0].f18 != 0) {
        sendPacket->h = gWirelessSession[0].f18 * sendPacket->linkLevel + sendPacket->h;
        {
            s32 observed = *(volatile s32 *)&gWirelessSession[0].f18;
            if (observed > 0) gWirelessSession[0].f18 = 1 - observed;
            else gWirelessSession[0].f18 = -1 - observed;
        }
    }
}
#pragma opt_strength_reduction reset
#pragma opt_propagation reset

#pragma opt_propagation off
void Wireless_UpdateSessionSystemState(TaskRecord *task)
{
    s32 systemState = WH_GetSystemState();
    s32 phase = gWirelessSession[0].phase;
    gWirelessLastSysState = systemState;
    gWirelessPhaseSnapshot = phase;
    if (systemState != 7) {
        if (systemState == 9) Wireless_SetPhase(4);
        return;
    }
    {
        u16 measuredChannel = WH_GetMeasureChannel();
        gWirelessSession[0].tgid++;
        WH_ParentConnect(4, gWirelessSession[0].tgid, measuredChannel);
    }
}
#pragma opt_propagation reset

void Wireless_UpdateSessionSharingState(TaskRecord *task)
{
    s32 systemState = WH_GetSystemState();
    gWirelessLastSysState = systemState;
    if (systemState == 3 || (systemState == 2 && gWirelessFoundParentCount == 0)) {
        gWirelessConnectionPhaseBlocked = 1;
    } else {
        gWirelessConnectionPhaseBlocked = 0;
    }
    Wireless_StepDataSharing();
    if (gWirelessPhaseSnapshot == gWirelessSession[0].phase) {
        gWirelessSession[0].phaseFrames++;
    }
}

s32 Wireless_OpenMessageWindow(WirelessTask *self, u32 messageId)
{
    u8 buf[0x10];
    WirelessMessageWindowParams windowParameters;
    s32 windowId;
    Msg_CopyRecord(messageId, buf);
    MI_CpuFill8(&windowParameters, 0, 0x24);
    windowParameters.transitionMode = 1;
    windowParameters.b3 = 1;
    windowParameters.b0 = 0;
    windowParameters.b1 = 0;
    windowParameters.titleSelector = 0;
    windowParameters.revealDelayMode = 1;
    windowParameters.xPlacementOperand = 0x7fff; windowParameters.yPlacementOperand = 0x7fff;
    windowParameters.frameStyle = 2;
    windowParameters.verticalAnchorMode = 0;
    windowParameters.sizeMode = 1;
    windowParameters.transitionMode = 1;
    windowId = Obj_CreateMessageWindow(&windowParameters, buf);
    Obj_SetWindowFrameColorPreset(windowId, 0);
    Obj_RequestOpenById(windowId);
    for (;;) {
        if (Obj_GetStateById(windowId) == 2) break;
        self->cb(1);
    }
    gWirelessMessageToggleStorage = 1;
    gWirelessMessageToggleCounter = 0;
    return windowId;
}

char gWirelessSendPacketName[8] = "ffta2";
