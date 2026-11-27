#include "types.h"

typedef struct {
    u8 pad[0x7c];
    u8 st;
    u8 cnt;
    u8 pad7e[0x26];
    s32 fa4;
    s32 fa8;
    s32 fac;
    s32 fb0;
    s32 fb4;
} W;

typedef struct {
    s32 code;
} M;

extern struct { u32 pad[1]; W *f4; } gUiWindowEntryUnitGrowthResultsFlowMode;
extern const char gUiWindowEntryResultSequenceLoadDescriptors[];
extern s32 ResourceLoad_Start(const char *, s32, W *);
extern void UiObj_SetRect(W *, s32, s32, s32, s32);
extern void UiObj_ShowTree(W *);
extern void UiObj_RequestDestroy(W *);
extern void ResourceLoad_RequestDestroy(s32);
extern void UiWindow_EnterEntryResultFlowState(W *, s32);
extern s32 UiWindow_ProcessEntryResultFlowState(W *);
extern s32 Stub_ReturnZero(W *, s32);

s32 UiWindow_HandleEntryResultSequenceMessage(W *self, M *m)
{
    switch (m->code) {
    case 1:
        self->cnt = 0;
        self->fa4 = 0;
        self->fa8 = 0;
        self->fac = 0;
        self->fb0 = 0;
        self->fb4 = ResourceLoad_Start(gUiWindowEntryResultSequenceLoadDescriptors, 0x11, self);
        self->st = 1;
        UiObj_SetRect(self, 0, 0, 0x100, 0xc0);
        gUiWindowEntryUnitGrowthResultsFlowMode.f4 = self;
        break;
    case 7:
        if (self->st == 1) {
            UiObj_ShowTree(self);
        } else {
            if (self->fb4 != 0) {
                ResourceLoad_RequestDestroy(self->fb4);
                self->fb4 = 0;
            }
            UiObj_RequestDestroy(self);
            self->st = 0x14;
        }
        break;
    case 5:
        UiWindow_EnterEntryResultFlowState(self, 2);
        break;
    case 8: {
        s32 r = UiWindow_ProcessEntryResultFlowState(self);
        if (r != 0) {
            UiWindow_EnterEntryResultFlowState(self, r);
        }
        break;
    }
    case 2:
        gUiWindowEntryUnitGrowthResultsFlowMode.f4 = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
