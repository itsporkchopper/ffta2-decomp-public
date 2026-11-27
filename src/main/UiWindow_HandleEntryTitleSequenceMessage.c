#include "types.h"

typedef struct { u8 pad[0xac]; s32 fac; } O;
typedef struct { s32 f0; s32 f4; } Msg;
extern struct { O *f0; } gUiWindows;
extern const char gUiWindowEntryTitleSequenceLoadDescriptor[];
extern void UiWindow_ResetRequestState(O *);
extern void MI_CpuCopy8(s32, void *, s32);
extern s32 ResourceLoad_Start(const char *, s32, O *);
extern void UiWindow_BuildEntryTitleSequence(O *);
extern void UiSequence_ProcessCommands(void);
extern void ResourceLoad_RequestDestroy(s32);
extern s32 Stub_ReturnZero(O *, s32);

s32 UiWindow_HandleEntryTitleSequenceMessage(O *self, Msg *m)
{
    switch (m->f0) {
    case 1:
        UiWindow_ResetRequestState(self);
        MI_CpuCopy8(m->f4, (u8 *)self + 0xb0, 8);
        self->fac = ResourceLoad_Start(gUiWindowEntryTitleSequenceLoadDescriptor, 1, self);
        gUiWindows.f0 = self;
        break;
    case 7:
        UiWindow_BuildEntryTitleSequence(self);
        break;
    case 8:
        UiSequence_ProcessCommands();
        break;
    case 2:
        if (self->fac != 0) {
            ResourceLoad_RequestDestroy(self->fac);
            self->fac = 0;
        }
        gUiWindows.f0 = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
