#include "types.h"

typedef struct {
    u32 nextEntryAddress;
    u32 previousEntryAddress;
    s32 useCount;
    u32 fc;
    s32 glyphTextureAddress;
    u8 pad14[4];
    s32 positionZ;
    u32 encodedTextAddress;
    u32 glyphPaletteIndex;
    u32 f24;
    s32 xyScaleFx12;
    u8 alpha;
    u8 pad2d;
    u16 color;
    u8 pad30[4];
    u16 expandedUnitCount;
    u16 lineWidth;
} TextLineListEntryView;

typedef struct {
    u32 entryListHeadAddress;
} TextLineListHeadView;

typedef struct {
    u8 pad[0xc];
    TextLineListHeadView *lineList;
} TextLineDisplayInstancePrefixView;

typedef struct {
    u8 pad[0x14];
    void *nodeDrawCallback;
    u32 pad18;
    TextLineListEntryView *lineListEntry;
} TextLineDisplayNodePrefixView;

extern TextLineListEntryView *Text_FindUnusedLineListEntry(TextLineListHeadView *lineList);
extern u32 List_Prepend(u32 listHeadAddress, TextLineListEntryView *entry);
extern void Heap_FreeById(s32 heapId, void *allocationAddressInOut);
extern void MI_CpuFill8(void *destination, s32 fillValue, u32 byteCount);
extern u16 Text_CountExpandedUnits(u32 encodedTextAddress);
extern u32 Heap_AllocById(s32 heapId, s32 byteCount);
extern void Text_BuildGlyphUpload(u32 destinationAddress, u32 encodedTextAddress, u32 unused, s32 immediateUpload);
extern void Text_UpdateLineListEntryScreenPosition(void);

void Text_SetLineListEntry(TextLineDisplayInstancePrefixView *displayInstance, TextLineDisplayNodePrefixView *displayNode, u32 encodedTextAddress, u32 glyphBuildArgument, u32 glyphPaletteIndex, u16 lineWidth)
{
    TextLineListEntryView *entry;
    entry = displayNode->lineListEntry;
    if (entry == 0) {
        displayNode->lineListEntry = Text_FindUnusedLineListEntry(displayInstance->lineList);
        displayInstance->lineList->entryListHeadAddress = List_Prepend(displayInstance->lineList->entryListHeadAddress, displayNode->lineListEntry);
        displayNode->lineListEntry->useCount = displayNode->lineListEntry->useCount + 1;
    } else {
        if (entry->glyphTextureAddress != -1) {
            Heap_FreeById(1, &entry->glyphTextureAddress);
        }
    }
    entry = displayNode->lineListEntry;
    MI_CpuFill8(&entry->glyphTextureAddress, 0, 0x24);
    entry->positionZ = -100;
    entry->xyScaleFx12 = 0x1000;
    entry->alpha = 0x1f;
    entry->glyphPaletteIndex = 0;
    entry->color = 0x7fff;
    displayNode->lineListEntry->encodedTextAddress = encodedTextAddress;
    displayNode->lineListEntry->f24 = glyphBuildArgument;
    {
        u16 expandedUnitCount = Text_CountExpandedUnits(displayNode->lineListEntry->encodedTextAddress);
        displayNode->lineListEntry->expandedUnitCount = expandedUnitCount;
    }
    displayNode->lineListEntry->lineWidth = lineWidth;
    {
        u32 glyphTextureAddress = Heap_AllocById(1, displayNode->lineListEntry->expandedUnitCount << 6);
        displayNode->lineListEntry->glyphTextureAddress = glyphTextureAddress;
    }
    displayNode->lineListEntry->glyphPaletteIndex = glyphPaletteIndex;
    Text_BuildGlyphUpload(displayNode->lineListEntry->glyphTextureAddress, displayNode->lineListEntry->encodedTextAddress, displayNode->lineListEntry->f24, 0);
    displayNode->nodeDrawCallback = Text_UpdateLineListEntryScreenPosition;
    displayNode->lineListEntry->xyScaleFx12 = 0x1000;
}
