#ifndef FFTA2_WIRELESS_SESSION_H
#define FFTA2_WIRELESS_SESSION_H

#include "types.h"

/* Types shared by the two halves of the wireless session unit
   (WirelessSessionRuntime.c and WirelessUiRuntime.c). */

typedef struct {
    s16 taskId;
    u8 pad[0xa];
    void (*cb)(s32);
} WirelessTask;

typedef struct {
    s32 resourceId;
    void *object;
    s32 linkLevel;
} WirelessUiState;

/* gWirelessSession, 0x20 bytes. */
typedef struct {
    u16 sessionCounter;   /* advanced once per session task frame */
    s16 handshakeStep;
    u16 channel;          /* 0 starts a channel measurement; else WH_ParentConnect's channel */
    s16 waitCounter;
    u16 sendCounter;      /* packets built */
    u16 tgid;
    s32 lastStepFailed;   /* the last data sharing step failed */
    s32 phaseFrames;      /* frames spent in the current phase */
    s32 phaseDeadline;
    s32 f18;              /* 2 after indication 0x10; folded into the next two packets */
    s32 phase;
} WirelessSessionState;

/* One data sharing packet: the send packet and each received slot. */
typedef struct {
    u8 p0[4];
    u16 sessionCounterStamp;
    u16 sendCounter;
    u8 handshakeStage;
    u8 a : 3;
    u8 linkLevel : 2;
    u8 h : 3;
    s8 name[22];
} WirelessPacket;

typedef char WirelessSessionStateSizeCheck[(sizeof(WirelessSessionState) == 0x20) ? 1 : -1];
typedef char WirelessPacketSizeCheck[(sizeof(WirelessPacket) == 0x20) ? 1 : -1];

extern WirelessUiState *gWirelessUi;
extern s8 gWirelessResult;
extern s8 gWirelessSessionStartOrExitSelectionStorage;

#endif
