#include "types.h"

#define FIELD_OFFSET(type, field) ((u32)&((type *)0)->field)

typedef struct {
    u32 words[0x54 / sizeof(u32)];
} NnsSoundDriverChannel;

typedef struct {
    u32 words[0x24 / sizeof(u32)];
} NnsSoundDriverPlayer;

typedef struct {
    u32 words[0x40 / sizeof(u32)];
} NnsSoundDriverTrack;

typedef struct {
    u32 words[0x40 / sizeof(u32)];
} NnsSoundDriverAlarm;

typedef struct {
    NnsSoundDriverChannel channels[16];
    NnsSoundDriverPlayer players[16];
    NnsSoundDriverTrack tracks[32];
    NnsSoundDriverAlarm alarms[8];
} NnsSoundDriverWork;

typedef struct {
    NnsSoundDriverWork work;
    u32 channelControl[16];
    NnsSoundDriverWork *workAddress;
    u32 lockedChannels;
    u32 reserved[6];
} NnsSoundDriverInfo;

typedef struct NnsSleepCallback {
    u32 callbackAddress;
    u32 argument;
    struct NnsSleepCallback *next;
} NnsSleepCallback;

typedef struct {
    s8 currentDriverInfo;
    u8 reserved01[3];
    u32 firstDriverInfoUpdate;
    u32 driverInfoCommandTag;
    u32 initialized;
    NnsSleepCallback preSleep;
    NnsSleepCallback postSleep;
    u8 driverInfoAlignment[0x18];
    NnsSoundDriverInfo driverInfo[2];
} NnsSoundMainState;

typedef char NnsSoundDriverWorkSize[(sizeof(NnsSoundDriverWork) == 0x1180) ? 1 : -1];
typedef char NnsSoundDriverInfoSize[(sizeof(NnsSoundDriverInfo) == 0x11e0) ? 1 : -1];
typedef char NnsSoundMainStateSize[(sizeof(NnsSoundMainState) == 0x2400) ? 1 : -1];
typedef char NnsSoundDriverInfoOffset[(FIELD_OFFSET(NnsSoundMainState, driverInfo) == 0x40) ? 1 : -1];

// linker-alias: gNnsSoundPreSleepCallback gNnsSoundInitState 0x10 .bss
// linker-alias: gNnsSoundPostSleepCallbackStorageBase gNnsSoundInitState 0x1c .bss
__declspec(align(32)) NnsSoundMainState gNnsSoundInitState;

extern u8 gNnsSoundPreSleepCallback[];
extern u8 gNnsSoundPostSleepCallbackStorageBase[];
extern void SND_Init(void);
extern void PM_PrependPreSleepCallback(void *callback);
extern void PM_AppendPostSleepCallback(void *callback);
extern void NNSi_SndInitResourceMgr(void);
extern void NNSi_SndCaptureInit(void);
extern void NNSi_SndPlayerInit(void);
extern void NnsSound_BeginSleep(void);
extern void NnsSound_EndSleep(void);

void NNS_SndInit(void)
{
    if (gNnsSoundInitState.initialized != 0) {
        return;
    }
    gNnsSoundInitState.initialized = 1;
    SND_Init();
    gNnsSoundInitState.preSleep.callbackAddress = (u32)NnsSound_BeginSleep;
    gNnsSoundInitState.preSleep.argument = 0;
    gNnsSoundInitState.postSleep.callbackAddress = (u32)NnsSound_EndSleep;
    gNnsSoundInitState.postSleep.argument = 0;
    PM_PrependPreSleepCallback(gNnsSoundPreSleepCallback);
    PM_AppendPostSleepCallback(gNnsSoundPostSleepCallbackStorageBase);
    NNSi_SndInitResourceMgr();
    NNSi_SndCaptureInit();
    NNSi_SndPlayerInit();
    gNnsSoundInitState.currentDriverInfo = -1;
    gNnsSoundInitState.firstDriverInfoUpdate = 1;
}

extern u32 SND_RecvCommandReply(u32 flag);
extern void NNSi_SndPlayerMain(void);
extern void NNSi_SndCaptureMain(void);
extern void NNSi_SndArcStrmMain(void);
extern void SND_FlushCommand(u32 flags);

void NNS_SndMain(void)
{
    while (SND_RecvCommandReply(0) != 0) {
    }
    NNSi_SndPlayerMain();
    NNSi_SndCaptureMain();
    NNSi_SndArcStrmMain();
    SND_FlushCommand(0);
}

extern void SND_SetMasterVolume(u32 volume);

void NNS_SndSetMasterVolume(u32 volume)
{
    SND_SetMasterVolume(volume);
}

extern void NNSi_SndCaptureBeginSleep(void);
extern void SND_StopTimer(u32 channels, u32 captures, u32 alarms, u32 flags);
extern u32 SND_GetCurrentCommandTag(void);
extern void SND_FlushCommand(u32 flags);
extern void SND_WaitForCommandProc(u32 n);

void NnsSound_BeginSleep(void)
{
    u32 t;
    NNSi_SndCaptureBeginSleep();
    SND_StopTimer(0, 0, 0, 0);
    t = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(t);
}

extern void NNSi_SndCaptureEndSleep(void);

void NnsSound_EndSleep(void)
{
    NNSi_SndCaptureEndSleep();
}
