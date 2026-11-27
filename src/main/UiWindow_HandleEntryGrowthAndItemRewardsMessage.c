#include "types.h"

typedef struct {
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
} Fl;

typedef struct {
    u32 b0 : 1;
} FlU;

typedef struct {
    u8 pad[0x7c];
    u8 st;
    u8 cnt;
    u16 h7e;
    u8 b80;
    u8 b81;
    u16 pad82;
    Fl fl;
    s32 f88;
    s32 f8c;
    s32 f90;
} W;

typedef struct {
    u16 h0;
    u8 b2;
    u8 b3;
} P;

typedef struct {
    s32 code;
    P *p;
} M;

extern struct { u32 pad[2]; W *f8; } gUiWindowEntryUnitGrowthResultsFlowMode;
extern const char gUiWindowEntryGrowthAndRewardsLoadDescriptors[];
extern s32 ResourceLoad_GetEntryDataHeader(void);
extern s32 SystemData_GetTable(s32);
extern s32 ResourceLoad_Start(const char *, s32, W *);
extern void UiObj_SetRect(W *, s32, s32, s32, s32);
extern s32 EventAudio_IsStreamActive(void);
extern void AudioStream_FadeVolumePercent(s32, s32);
extern void UiObj_ShowTree(W *);
extern void UiWindow_EnterEntryGrowthAndItemRewardsState(W *, s32);
extern s32 UiWindow_ProcessEntryGrowthAndItemRewardsState(W *);
extern void ResourceLoad_RequestDestroy(s32);
extern s32 Stub_ReturnZero(W *, s32);

s32 UiWindow_HandleEntryGrowthAndItemRewardsMessage(W *self, M *m)
{
    switch (m->code) {
    case 1: {
        P *p = m->p;
        s32 r5;
        self->st = 0;
        self->h7e = p->h0;
        r5 = 3;
        self->b80 = p->b2;
        self->b81 = p->b3;
        *(u32 *)&self->fl = 0;
        self->f88 = 0;
        if (ResourceLoad_GetEntryDataHeader() == 0) {
            if (SystemData_GetTable(0xa) == 0) {
                r5 = 4;
            }
        }
        self->f90 = ResourceLoad_Start(gUiWindowEntryGrowthAndRewardsLoadDescriptors, r5, self);
        UiObj_SetRect(self, 0, 0, 0x100, 0xc0);
        if (EventAudio_IsStreamActive() != 0) {
            AudioStream_FadeVolumePercent(0x1e, 0);
            *(u32 *)&self->fl |= 2;
        }
        gUiWindowEntryUnitGrowthResultsFlowMode.f8 = self;
        break;
    }
    case 7:
        UiObj_ShowTree(self);
        break;
    case 5:
        ((FlU *)&self->fl)->b0 = 1;
        UiWindow_EnterEntryGrowthAndItemRewardsState(self, 1);
        break;
    case 8:
        if (self->fl.b0 != 0) {
            s32 r = UiWindow_ProcessEntryGrowthAndItemRewardsState(self);
            if (r != 0) {
                UiWindow_EnterEntryGrowthAndItemRewardsState(self, r);
            }
        }
        break;
    case 2:
        if (self->f90 != 0) {
            ResourceLoad_RequestDestroy(self->f90);
            self->f90 = 0;
        }
        gUiWindowEntryUnitGrowthResultsFlowMode.f8 = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
