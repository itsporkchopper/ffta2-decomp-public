#include "types.h"
typedef struct { u8 textVariantGroup, firstSegmentValueSource; u16 firstSegmentPrefixMessageId; u8 secondSegmentValueSource, p5; u16 secondSegmentPrefixMessageId; u8 formatKindSource, p9; u16 finalSegmentPrefixMessageId; u16 finalSegmentMessageIdBase; } UiWindowSegmentedPageDescriptorView;
typedef struct { u8 pad[2]; UiWindowSegmentedPageDescriptorView pageDescriptors[2]; } UiWindowSegmentedPageVariantRowView;
typedef struct {
    u8 p0[0x80]; u32 unitAddress; u16 menuEntryIndex; u16 menuEntryDefinitionIndex; u8 primaryFormatKind; u8 secondaryFormatKind; u8 p8a[2]; s32 useVariantOneDescriptors : 1;
    u8 pageCount; u8 pageIndex; u8 variantRecordIndex; u8 textVariantSelector; u8 p94[0xc]; u8 formattedTextBuffer[0x80];
} UiWindowSegmentedPageStateView;
typedef struct { u8 p[0x21]; u8 f21; } C;
typedef struct { u8 segmentAssemblyBuffer[0x3e]; u8 secondSegmentBuffer[0x3e]; } UiWindowSegmentedTextScratchBuffers;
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
s32 UiWindow_FormatSegmentedTextPage(UiWindowSegmentedPageStateView *pageState)
{
    C *c;
    u32 v;
    UiWindowSegmentedPageDescriptorView *pageDescriptor;
    void *x;
    u32 m;
    UiWindowSegmentedTextScratchBuffers segmentBuffers;
    u8 *finalSegmentBuffer;
    s32 formatSelector;
    s32 useAlternateTextVariantGroup;
    u32 pageIndex;
    MI_CpuFill8(&segmentBuffers, 0, 0x7c);
    pageState->textVariantSelector = 0;
    c = SystemData_GetMenuEntryDefinition(pageState->menuEntryDefinitionIndex);
    pageIndex = pageState->pageIndex;
    if (pageIndex >= 2) return 0;
    if (pageState->useVariantOneDescriptors != 0) pageDescriptor = &gUiWindowSegmentedPageVariantOneRecordPrefix[pageState->variantRecordIndex].pageDescriptors[pageIndex]; else pageDescriptor = &gUiWindowSegmentedPageVariantZeroRecordPrefix[pageState->variantRecordIndex].pageDescriptors[pageIndex];
    switch (pageDescriptor->firstSegmentValueSource) {
    case 0:
        APP(segmentBuffers.segmentAssemblyBuffer, pageDescriptor->firstSegmentPrefixMessageId, (u16)Unit_GetProperty(pageState->unitAddress, 9))
        break;
    case 1:
        APP(segmentBuffers.segmentAssemblyBuffer, pageDescriptor->firstSegmentPrefixMessageId, (u16)(pageState->menuEntryIndex + 0x1770))
        break;
    case 2:
        segmentBuffers.segmentAssemblyBuffer[0] = 0;
        break;
    default:
        return 0;
    }
    switch (pageDescriptor->secondSegmentValueSource) {
    case 0:
        APP(segmentBuffers.secondSegmentBuffer, pageDescriptor->secondSegmentPrefixMessageId, (u16)(pageState->menuEntryIndex + 0x1770))
        break;
    case 1:
        APP(segmentBuffers.secondSegmentBuffer, pageDescriptor->secondSegmentPrefixMessageId, (u16)(c->f21 + 0x1388))
        break;
    default:
        return 0;
    }
    Text_GetSizeWithTerminator(segmentBuffers.secondSegmentBuffer);
    Text_GetSizeWithTerminator(segmentBuffers.segmentAssemblyBuffer);
    c = (C *)Text_ConcatFirstSegments(pageState->formattedTextBuffer, segmentBuffers.segmentAssemblyBuffer, segmentBuffers.secondSegmentBuffer);
    MI_CpuFill8(&segmentBuffers, 0, 0x7c);
    switch (pageDescriptor->formatKindSource) {
    case 0: formatSelector = pageState->primaryFormatKind; break;
    case 1: formatSelector = pageState->secondaryFormatKind; break;
    default: return 0;
    }
    useAlternateTextVariantGroup = 0;
    switch (formatSelector) {
    case 2: formatSelector = 0; break;
    case 3: formatSelector = 1; break;
    case 4: formatSelector = 4; useAlternateTextVariantGroup = 1; break;
    case 5: formatSelector = 3; useAlternateTextVariantGroup = 1; break;
    case 6: formatSelector = 2; useAlternateTextVariantGroup = 1; break;
    default: return 0;
    }
    switch (pageDescriptor->textVariantGroup) {
    case 1:
        if (useAlternateTextVariantGroup == 0) pageState->textVariantSelector = 1; else pageState->textVariantSelector = 4;
        break;
    case 2:
        if (useAlternateTextVariantGroup == 0) pageState->textVariantSelector = 2; else pageState->textVariantSelector = 5;
        break;
    case 3:
        if (useAlternateTextVariantGroup == 0) pageState->textVariantSelector = 0; else pageState->textVariantSelector = 3;
        break;
    }
    {
        x = Msg_GetString(pageDescriptor->finalSegmentPrefixMessageId, 0, 0);
        v = (u32)Msg_GetString((u16)(pageDescriptor->finalSegmentMessageIdBase + formatSelector), 0, 0);
        m = Text_GetSizeWithTerminator(x);
        if (m + Text_GetSizeWithTerminator((void *)v) > 0x3e) return 0;
        Text_Concat(segmentBuffers.segmentAssemblyBuffer, x, (void *)v);
        v = Text_GetLineLength(segmentBuffers.segmentAssemblyBuffer);
        (segmentBuffers.segmentAssemblyBuffer)[v] = Text_MakeControlCode(9);
        ((segmentBuffers.segmentAssemblyBuffer) + 1)[v] = Text_MakeControlArgument(9, 0);
        ((segmentBuffers.segmentAssemblyBuffer) + 2)[v] = Text_MakeControlCode(1);
        ((segmentBuffers.segmentAssemblyBuffer) + 3)[v] = Text_MakeControlArgument(1, 0);
        ((segmentBuffers.segmentAssemblyBuffer) + 4)[v] = 0;
    }
    finalSegmentBuffer = segmentBuffers.segmentAssemblyBuffer;
    if (Text_GetSizeWithTerminator(pageState->formattedTextBuffer) + Text_GetSizeWithTerminator(finalSegmentBuffer) > 0x80) return 0;
    Text_ConcatFirstSegments(pageState->formattedTextBuffer + ((s32)c - 1), pageState->formattedTextBuffer + ((s32)c - 1), finalSegmentBuffer);
    return 1;
}
