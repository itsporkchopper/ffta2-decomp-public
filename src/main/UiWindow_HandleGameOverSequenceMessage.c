#include "types.h"

typedef struct {
    u8 pad[0xac];
    u8 bac;
    u8 pad_ad[0x1ac - 0xad];
    void *f1ac;
} O;

typedef struct {
    u32 f0;
} Msg;

typedef struct { u32 pad[11]; void *f2c; } G1;

extern G1 gUiWindows;

extern void *ResourceLoad_Start(const void *a, s32 b, void *c);
extern void ResourceLoad_RequestDestroy(void *p);
extern void UiWindow_ResetRequestState(void *o);
extern void UiSequence_ProcessCommands(void *o);
extern void UiWindow_BuildGameOverSequence(void *o);
extern u32 Stub_ReturnZero(void *o, s32 v);

u32 UiWindow_HandleGameOverSequenceMessage(O *o, Msg *m)
{
    switch (m->f0) {
    case 1:
        UiWindow_ResetRequestState(o);
        o->bac = 0;
        o->f1ac = ResourceLoad_Start(0, 0, o);
        gUiWindows.f2c = o;
        break;
    case 7:
        UiWindow_BuildGameOverSequence(o);
        o->bac = 1;
        break;
    case 8:
        UiSequence_ProcessCommands(o);
        break;
    case 4:
        o->bac = 3;
        break;
    case 2:
        if (o->f1ac != 0) {
            ResourceLoad_RequestDestroy(o->f1ac);
            o->f1ac = 0;
        }
        gUiWindows.f2c = 0;
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
