#include "types.h"

typedef struct {
    u8 b0;
    u8 b1;
    u16 pad2;
    const void *f4;
    u8 b8;
    u8 b9;
    u16 padA;
    u32 fc;
} T;

typedef struct {
    u8 pad[0xac];
    s32 a : 1;
    s32 b : 1;
    s32 rest : 30;
    void *fb0;
    u32 fb4;
    u8 padb8[0x190 - 0xb8];
    T t;
} O;

typedef struct {
    u32 f0;
    void *f4;
} Msg;

typedef struct { u32 pad[12]; void *f30; } G1;

extern G1 gUiWindows;
extern const u8 gUiWindowBattleClearLoadKeyStorage[];

extern void UiWindow_ResetRequestState(void *o);
extern void MI_CpuCopy8(void *src, void *dst, s32 n);
extern void *ResourceLoad_Start(void *a, s32 b, void *c);
extern void ResourceLoad_RequestDestroy(void *p);
extern s32 EventAudio_IsStreamActive(void);
extern void AudioStream_FadeVolumePercent(s32 a, s32 b);
extern void UiWindow_BuildBattleClearSequence(void *o);
extern s32 AudioStream_GetVolumePercent(void);
extern void AudioStream_RequestDrain(void);
extern s32 AudioStream_IsDrainComplete(void);
extern void AudioStream_Stop(void);
extern void UiSequence_ProcessCommands(void *o);
extern void Battle_ResetMarkedRosterUnitState(void);
extern u32 Stub_ReturnZero(void *o, s32 v);

u32 UiWindow_HandleBattleClearSequenceMessage(O *o, Msg *m)
{
    switch (m->f0) {
    case 1:
        UiWindow_ResetRequestState(o);
        MI_CpuCopy8(m->f4, &o->fb4, 8);
        o->t.b0 = 1;
        o->t.b1 = 0xff;
        o->t.f4 = gUiWindowBattleClearLoadKeyStorage;
        {
            u32 v;
            if (o->fb4 == 0) v = 0x31; else v = 0x32;
            o->t.b8 = 8;
            o->t.b9 = 0xff;
            o->t.fc = v;
        }
        o->fb0 = ResourceLoad_Start(&o->t, 2, o);
        o->a = 0;
        o->b = 0;
        if (EventAudio_IsStreamActive() != 0) {
            AudioStream_FadeVolumePercent(0x1e, 0);
            o->a = -1;
        }
        gUiWindows.f30 = o;
        break;
    case 7:
        UiWindow_BuildBattleClearSequence(o);
        break;
    case 8:
        if (o->a != 0) {
            if (AudioStream_GetVolumePercent() != 0) break;
            o->a = 0;
            AudioStream_RequestDrain();
            o->b = -1;
        }
        if (o->b != 0) {
            if (AudioStream_IsDrainComplete() == 0) break;
            AudioStream_Stop();
            o->b = 0;
        }
        UiSequence_ProcessCommands(o);
        break;
    case 2:
        if (o->fb0 != 0) {
            ResourceLoad_RequestDestroy(o->fb0);
            o->fb0 = 0;
        }
        if (o->fb4 == 1) {
            Battle_ResetMarkedRosterUnitState();
        }
        gUiWindows.f30 = 0;
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
