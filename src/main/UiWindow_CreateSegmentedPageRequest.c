#include "types.h"
typedef struct {
    s32 f0;
    u32 pad4;
    s32 f8;
    s32 fc;
    u8 b10;
    u8 pad11[3];
    u32 b14 : 1;
    u32 rest : 31;
    u32 f18;
    u32 f1c;
    u16 h20;
    u16 pad22;
    u32 pad24;
    void *f28;
    void *f2c;
} W;
typedef struct { u8 a; u8 b; u8 pad[2]; u32 p; } S;
typedef struct {
    u8 pad0[0x80];
    u32 f80;
    u16 h84;
    u8 pad86[6];
    u32 f8c;
    u8 b90;
    u8 b91;
    u8 b92;
    u8 b93;
    u16 h94;
    u16 h96;
    u16 h98;
    u16 h9a;
    u32 f9c;
    u8 pada0[0x80];
    u32 f120;
    u32 f124;
} O;
extern const u8 gUiWindowSegmentedPageVariantOneRecordPrefix[];
extern const u8 gUiWindowSegmentedPageVariantZeroRecordPrefix[];
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern s32 UiWindow_FormatSegmentedTextPage(O *o);
extern u32 UiWindow_CreateSegmentedTextRequest(W *w, u32 b);
extern void *ResourceLoad_GetSoundPlayerByKey(u32 a, u32 b);
extern void SndPlayer_Start(void *a, u32 b);
extern void MenuWidget_ApplyEntryStateFourteenTransition(u32 a);
void UiWindow_CreateSegmentedPageRequest(O *o, u32 b)
{
    W w;
    S s;
    const u8 *tab;
    MI_CpuFill8(&w, 0, 0x30);
    MI_CpuFill8(&w, 0, 0x18);
    w.f0 = 2;
    w.f8 = 1;
    w.b14 = 1;
    w.fc = 1;
    w.b10 = 0xf8;
    if (UiWindow_FormatSegmentedTextPage(o) != 0) {
        w.f18 = (u32)o + 0xa0;
        w.f1c = o->b93;
    } else {
        w.h20 = 0xbf68;
        w.f1c = 0;
    }
    w.f2c = o;
    if (o->f80 == 0) {
        w.f8 = 0;
    } else {
        s.a = 1;
        s.b = 0;
        s.p = o->f80;
        w.f28 = &s;
    }
    o->f120 = UiWindow_CreateSegmentedTextRequest(&w, b);
    if (((s32)(o->f8c << 31) >> 31) != 0) {
        o->b90 = gUiWindowSegmentedPageVariantOneRecordPrefix[o->b92 * 30];
    } else {
        o->b90 = gUiWindowSegmentedPageVariantZeroRecordPrefix[o->b92 * 30];
    }
    o->b91 = 0;
    o->h94 = 0;
    o->h96 = 0;
    o->h98 = 0x14;
    o->h9a = 3;
    if (((s32)(o->f9c << 31) >> 31) == 0) return;
    if (o->b90 != 1) return;
    SndPlayer_Start(ResourceLoad_GetSoundPlayerByKey(o->f124, 0x2e), 0);
    MenuWidget_ApplyEntryStateFourteenTransition(o->h84);
    o->h98 = 0x3c;
}
