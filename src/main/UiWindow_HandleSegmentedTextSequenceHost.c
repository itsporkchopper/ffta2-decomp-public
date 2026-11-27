#pragma opt_propagation off
#pragma opt_common_subs off
#include "types.h"
typedef struct { u32 b0 : 1; u32 rest : 31; } Fu;
typedef struct { s32 b0 : 1; s32 rest : 31; } Fs;
typedef struct { u16 h0; u16 h2; u8 b4; u8 b5; u8 pad6[2]; Fs f8; } Q;
typedef struct { u8 b0; u8 pad[3]; u32 f4; Q *f8; } D;
typedef struct { s32 type; D *p; u32 id; } M;
typedef struct {
    u8 pad0[0x7c];
    u8 b7c;
    u8 pad7d[3];
    u32 f80;
    u16 h84;
    u16 h86;
    u8 b88;
    u8 b89;
    u8 pad8a[2];
    Fu f8c;
    u8 pad90[2];
    u8 b92;
    u8 pad93[9];
    u32 f9c;
    u8 pada0[0x80];
    u32 f120;
    u32 f124;
} O;
extern u8 gUiWindowSegmentedSequenceSoundPlayerLoadDescriptor[];
extern u8 gUiWindowSegmentedTextLayoutLoadDescriptor[];
extern u8 gUiWindowSegmentedTextLayoutKeyStorage[];
extern u32 ResourceLoad_Start(void *s, s32 a, void *o);
extern void UiWindow_OpenSegmentedSequenceMessage(O *o);
extern void UiWindow_CreateSegmentedPageRequest(O *o, u32 b);
extern u32 ResourceLoad_GetFilePayloadByKey(u32 a, void *b);
extern void UiObj_SetRect(void *o, s32 a, s32 b, u32 c, u32 d);
extern void UiObj_ShowTree(void *o);
extern s32 Stub_ReturnZero(void *o, s32 a);
extern s32 UiWindow_IsRequestReadyToAdvance(u32 a);
extern s32 UiWindow_PollSegmentedTextAdvance(O *o);
extern s32 UiWindow_AdvanceSegmentedTextPage(O *o);
extern void UiSequence_RequestAdvance(u32 a);
extern s32 UiWindow_IsRequestComplete(u32 a);
extern void UiWindow_DestroyRequest(u32 a);
extern void ResourceLoad_RequestDestroy(u32 a);
s32 UiWindow_HandleSegmentedTextSequenceHost(O *o, M *m)
{
    D *d;
    u32 z;
    u32 fl;
    switch (m->type) {
    case 1:
        z = 0;
        fl = z & ~4;
        d = m->p;
        o->b92 = d->b0;
        o->f80 = d->f4;
        o->h84 = d->f8->h0;
        o->h86 = d->f8->h2;
        o->b88 = d->f8->b4;
        o->b89 = d->f8->b5;
        o->f8c.b0 = d->f8->f8.b0;
        o->f120 = z;
        o->f9c = fl;
        if (o->b92 != 0) { if (o->b92 != 2) { if (o->b92 != 3) goto skip1; } }
        if (o->b89 != 4) { if (o->b89 != 5) { if (o->b89 != 6) goto skip1; } }
        o->f9c = (o->f9c & ~1) | 1;
    skip1:
        if (o->b92 != 4) { if (o->b92 != 5) { if (o->b92 != 6) o->f9c |= 4; } }
        o->b7c = 1;
        if (((s32)(o->f9c << 31) >> 31) != 0) {
            o->f124 = ResourceLoad_Start(gUiWindowSegmentedSequenceSoundPlayerLoadDescriptor, 2, o);
        } else if (((s32)(o->f9c << 29) >> 31) != 0) {
            o->f124 = ResourceLoad_Start(gUiWindowSegmentedTextLayoutLoadDescriptor, 1, o);
        } else {
            o->f124 = ResourceLoad_Start(0, 0, o);
        }
        break;
    case 7:
        if (o->b92 != 4) { if (o->b92 != 5) { if (o->b92 != 6) goto old; } }
        UiWindow_OpenSegmentedSequenceMessage(o);
        goto done7;
    old:
        UiWindow_CreateSegmentedPageRequest(o, ResourceLoad_GetFilePayloadByKey(o->f124, gUiWindowSegmentedTextLayoutKeyStorage));
    done7:
        UiObj_SetRect(o, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(o);
        break;
    case 3:
        o->b7c = 3;
        break;
    case 8:
        switch (o->b7c) {
        case 3:
            if (UiWindow_IsRequestReadyToAdvance(o->f120) != 0) o->b7c = 4;
            break;
        case 4:
            if (UiWindow_PollSegmentedTextAdvance(o) != 0) {
                if (UiWindow_AdvanceSegmentedTextPage(o) == 0) {
                    UiSequence_RequestAdvance(o->f120);
                    o->b7c = 5;
                }
            }
            break;
        case 5:
            if (UiWindow_IsRequestComplete(o->f120) != 0) {
                UiWindow_DestroyRequest(o->f120);
                o->f120 = 0;
                o->b7c = 6;
            }
            break;
        }
        break;
    case 2:
        if (o->f124 != 0) {
            ResourceLoad_RequestDestroy(o->f124);
            o->f124 = 0;
        }
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
