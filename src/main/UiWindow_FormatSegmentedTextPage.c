#include "types.h"
typedef struct { u8 textVariantGroup, firstSegmentValueSource; u16 firstSegmentPrefixMessageId; u8 secondSegmentValueSource, p5; u16 secondSegmentPrefixMessageId; u8 formatKindSource, p9; u16 finalSegmentPrefixMessageId; u16 finalSegmentMessageIdBase; } UiWindowSegmentedPageDescriptorView;
typedef struct { u8 pad[2]; UiWindowSegmentedPageDescriptorView pageDescriptors[2]; } UiWindowSegmentedPageVariantRowView;
typedef struct {
    u8 p0[0x80]; u32 unitAddress; u16 f84; u16 menuEntryDefinitionIndex; u8 primaryFormatKind; u8 secondaryFormatKind; u8 p8a[2]; s32 useVariantOneDescriptors : 1;
    u8 pageCount; u8 pageIndex; u8 variantRecordIndex; u8 textVariantSelector; u8 p94[0xc]; u8 formattedTextBuffer[0x80];
} UiWindowSegmentedPageStateView;
typedef struct { u8 p[0x21]; u8 f21; } C;
typedef struct { u8 a[0x3e]; u8 b[0x3e]; } UiWindowSegmentedTextScratchBuffers;
extern UiWindowSegmentedPageVariantRowView gUiWindowSegmentedPageVariantOneRecordPrefix[];
extern UiWindowSegmentedPageVariantRowView gUiWindowSegmentedPageVariantZeroRecordPrefix[];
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
s32 UiWindow_FormatSegmentedTextPage(UiWindowSegmentedPageStateView *a)
{
    C *c;
    u32 v;
    UiWindowSegmentedPageDescriptorView *pageDescriptor;
    void *x;
    u32 m;
    UiWindowSegmentedTextScratchBuffers w;
    u8 *bp;
    s32 r8;
    s32 fl;
    u32 pageIndex;
    MI_CpuFill8(&w, 0, 0x7c);
    a->textVariantSelector = 0;
    c = SystemData_GetMenuEntryDefinition(a->menuEntryDefinitionIndex);
    pageIndex = a->pageIndex;
    if (pageIndex >= 2) return 0;
    if (a->useVariantOneDescriptors != 0) pageDescriptor = &gUiWindowSegmentedPageVariantOneRecordPrefix[a->variantRecordIndex].pageDescriptors[pageIndex]; else pageDescriptor = &gUiWindowSegmentedPageVariantZeroRecordPrefix[a->variantRecordIndex].pageDescriptors[pageIndex];
    switch (pageDescriptor->firstSegmentValueSource) {
    case 0:
        APP(w.a, pageDescriptor->firstSegmentPrefixMessageId, (u16)Unit_GetProperty(a->unitAddress, 9))
        break;
    case 1:
        APP(w.a, pageDescriptor->firstSegmentPrefixMessageId, (u16)(a->f84 + 0x1770))
        break;
    case 2:
        w.a[0] = 0;
        break;
    default:
        return 0;
    }
    switch (pageDescriptor->secondSegmentValueSource) {
    case 0:
        APP(w.b, pageDescriptor->secondSegmentPrefixMessageId, (u16)(a->f84 + 0x1770))
        break;
    case 1:
        APP(w.b, pageDescriptor->secondSegmentPrefixMessageId, (u16)(c->f21 + 0x1388))
        break;
    default:
        return 0;
    }
    Text_GetSizeWithTerminator(w.b);
    Text_GetSizeWithTerminator(w.a);
    c = (C *)Text_ConcatFirstSegments(a->formattedTextBuffer, w.a, w.b);
    MI_CpuFill8(&w, 0, 0x7c);
    switch (pageDescriptor->formatKindSource) {
    case 0: r8 = a->primaryFormatKind; break;
    case 1: r8 = a->secondaryFormatKind; break;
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
    switch (pageDescriptor->textVariantGroup) {
    case 1:
        if (fl == 0) a->textVariantSelector = 1; else a->textVariantSelector = 4;
        break;
    case 2:
        if (fl == 0) a->textVariantSelector = 2; else a->textVariantSelector = 5;
        break;
    case 3:
        if (fl == 0) a->textVariantSelector = 0; else a->textVariantSelector = 3;
        break;
    }
    {
        x = Msg_GetString(pageDescriptor->finalSegmentPrefixMessageId, 0, 0);
        v = (u32)Msg_GetString((u16)(pageDescriptor->finalSegmentMessageIdBase + r8), 0, 0);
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
    if (Text_GetSizeWithTerminator(a->formattedTextBuffer) + Text_GetSizeWithTerminator(bp) > 0x80) return 0;
    Text_ConcatFirstSegments(a->formattedTextBuffer + ((s32)c - 1), a->formattedTextBuffer + ((s32)c - 1), bp);
    return 1;
}
