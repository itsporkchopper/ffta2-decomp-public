#include "types.h"
typedef struct { u8 f0, f1; u16 f2; u8 f4, p5; u16 f6; u8 f8, p9; u16 fa; u16 fc; } T;
typedef struct { u8 pad[2]; T e[2]; } Row;
typedef struct {
    u8 p0[0x80]; u32 f80; u16 f84; u16 f86; u8 f88; u8 f89; u8 p8a[2]; s32 f8c : 1;
    u8 f90; u8 f91; u8 f92; u8 f93; u8 p94[0xc]; u8 fa0[0x80];
} A;
typedef struct { u8 p[0x21]; u8 f21; } C;
typedef struct { u8 a[0x3e]; u8 b[0x3e]; } W;
extern Row gUiWindowSegmentedPageVariantOneRecordPrefix[];
extern Row gUiWindowSegmentedPageVariantZeroRecordPrefix[];
extern void MI_CpuFill8(void *, u32, u32);
extern C *SystemData_GetMenuEntryDefinition(u32);
extern u32 Unit_GetProperty(u32, u32);
extern void *Msg_GetString(u32, u32, u32);
extern u32 Text_GetSizeWithTerminator(void *);
extern void Text_Concat(void *, void *, void *);
extern s32 Text_GetLineLength(void *);
extern u32 Text_MakeControlCode(u32);
extern u32 Text_MakeControlArgument(u32, u32);
extern s32 Text_ConcatFirstSegments(void *, void *, void *);
#define APP(bp, h, idv) \
    { \
        v = idv; \
        x = Msg_GetString(h, 0, 0); \
        v = (u32)Msg_GetString(v, 0, 0); \
        m = Text_GetSizeWithTerminator(x); \
        if (m + Text_GetSizeWithTerminator((void *)v) > 0x3e) return 0; \
        Text_Concat(bp, x, (void *)v); \
        v = Text_GetLineLength(bp); \
        (bp)[v] = Text_MakeControlCode(0); \
        ((bp) + 1)[v] = Text_MakeControlArgument(0, 0); \
        ((bp) + 2)[v] = 0; \
    }
#pragma opt_lifetimes off
#pragma opt_common_subs off
s32 UiWindow_FormatSegmentedTextPage(A *a)
{
    C *c;
    u32 v;
    T *t;
    void *x;
    u32 m;
    W w;
    u8 *bp;
    s32 r8;
    s32 fl;
    u32 k;
    MI_CpuFill8(&w, 0, 0x7c);
    a->f93 = 0;
    c = SystemData_GetMenuEntryDefinition(a->f86);
    k = a->f91;
    if (k >= 2) return 0;
    if (a->f8c != 0) t = &gUiWindowSegmentedPageVariantOneRecordPrefix[a->f92].e[k]; else t = &gUiWindowSegmentedPageVariantZeroRecordPrefix[a->f92].e[k];
    switch (t->f1) {
    case 0:
        APP(w.a, t->f2, (u16)Unit_GetProperty(a->f80, 9))
        break;
    case 1:
        APP(w.a, t->f2, (u16)(a->f84 + 0x1770))
        break;
    case 2:
        w.a[0] = 0;
        break;
    default:
        return 0;
    }
    switch (t->f4) {
    case 0:
        APP(w.b, t->f6, (u16)(a->f84 + 0x1770))
        break;
    case 1:
        APP(w.b, t->f6, (u16)(c->f21 + 0x1388))
        break;
    default:
        return 0;
    }
    Text_GetSizeWithTerminator(w.b);
    Text_GetSizeWithTerminator(w.a);
    c = (C *)Text_ConcatFirstSegments(a->fa0, w.a, w.b);
    MI_CpuFill8(&w, 0, 0x7c);
    switch (t->f8) {
    case 0: r8 = a->f88; break;
    case 1: r8 = a->f89; break;
    default: return 0;
    }
    fl = 0;
    switch (r8) {
    case 2: r8 = 0; break;
    case 3: r8 = 1; break;
    case 4: r8 = 4; fl = 1; break;
    case 5: r8 = 3; fl = 1; break;
    case 6: r8 = 2; fl = 1; break;
    default: return 0;
    }
    switch (t->f0) {
    case 1:
        if (fl == 0) a->f93 = 1; else a->f93 = 4;
        break;
    case 2:
        if (fl == 0) a->f93 = 2; else a->f93 = 5;
        break;
    case 3:
        if (fl == 0) a->f93 = 0; else a->f93 = 3;
        break;
    }
    {
        x = Msg_GetString(t->fa, 0, 0);
        v = (u32)Msg_GetString((u16)(t->fc + r8), 0, 0);
        m = Text_GetSizeWithTerminator(x);
        if (m + Text_GetSizeWithTerminator((void *)v) > 0x3e) return 0;
        Text_Concat(w.a, x, (void *)v);
        v = Text_GetLineLength(w.a);
        (w.a)[v] = Text_MakeControlCode(9);
        ((w.a) + 1)[v] = Text_MakeControlArgument(9, 0);
        ((w.a) + 2)[v] = Text_MakeControlCode(1);
        ((w.a) + 3)[v] = Text_MakeControlArgument(1, 0);
        ((w.a) + 4)[v] = 0;
    }
    bp = w.a;
    if (Text_GetSizeWithTerminator(a->fa0) + Text_GetSizeWithTerminator(bp) > 0x80) return 0;
    Text_ConcatFirstSegments(a->fa0 + ((s32)c - 1), a->fa0 + ((s32)c - 1), bp);
    return 1;
}
