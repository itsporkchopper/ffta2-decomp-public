#include "types.h"

typedef struct {
    u8 pad[0xac];
    u8 bac;
    u8 pad_ad[0x1a4 - 0xad];
    void *f1a4;
} O;

typedef struct {
    u32 f0;
} Msg;

typedef struct { u32 pad[13]; void *f34; } G1;

extern G1 gUiWindows;
extern const u8 gUiWindowTimedBattleStartSequenceLoadDescriptor[];

extern void *ResourceLoad_Start(const void *a, s32 b, void *c);
extern void ResourceLoad_RequestDestroy(void *p);
extern void *ResourceLoad_ReleaseAndRestoreDisplacedCommonBanks(void *p);
extern void UiWindow_ResetRequestState(void *o);
extern s32 UiSequence_ProcessCommands(void *o);
extern void UiWindow_BuildTimedBattleStartSequence(void *o);
extern void UiObj_RequestDestroy(void *o);
extern u32 Stub_ReturnZero(void *o, s32 v);

u32 UiWindow_HandleTimedBattleStartSequenceMessage(O *o, Msg *m)
{
    switch (m->f0) {
    case 1:
        UiWindow_ResetRequestState(o);
        o->bac = 0;
        o->f1a4 = ResourceLoad_Start(gUiWindowTimedBattleStartSequenceLoadDescriptor, 1, o);
        gUiWindows.f34 = o;
        break;
    case 7:
        if (o->bac == 0) {
            UiWindow_BuildTimedBattleStartSequence(o);
            o->bac = 1;
        } else {
            if (o->f1a4 != 0) {
                ResourceLoad_RequestDestroy(o->f1a4);
                o->f1a4 = 0;
            }
            UiObj_RequestDestroy(o);
            o->bac = 3;
        }
        break;
    case 8:
        if (o->bac == 1) {
            if (UiSequence_ProcessCommands(o) != 0) {
                if (o->f1a4 != 0) {
                    o->f1a4 = ResourceLoad_ReleaseAndRestoreDisplacedCommonBanks(o->f1a4);
                }
                if (o->f1a4 != 0) {
                    o->bac = 2;
                } else {
                    UiObj_RequestDestroy(o);
                    o->bac = 3;
                }
            }
        }
        break;
    case 2:
        gUiWindows.f34 = 0;
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
