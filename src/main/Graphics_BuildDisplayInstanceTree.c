#include "types.h"
typedef struct DisplayTreeResourceNodePrefixView {
    u32 f0a : 5;
    u32 paletteEffectMode : 4;
    u32 f9 : 17;
    u32 skipPaletteBufferAllocation : 1;
    u32 rest : 5;
    u32 pad[7];
    u32 displayEntryIndex;
    u32 pad2[2];
    u16 firstChildNodeIndex;
    u16 pad3;
    u16 nextSiblingNodeIndex;
    u16 pad4;
    u16 nextKeyframeIndex;
    u16 pad5;
    u16 nextVariantKeyframeIndex;
} DisplayTreeResourceNodePrefixView;
typedef struct DisplayTreeRuntimeNodeView {
    DisplayTreeResourceNodePrefixView *rootAnimationKeyframe;
    u32 resourceNodeIndex;
    u32 pad8;
    u32 paletteBufferAddress;
    u32 paletteUploadDestination;
    u32 pad14[3];
    u8 nodeAlpha;
    u8 alphaControlBits;
    u8 pad22[10];
    struct DisplayTreeRuntimeNodeView *nextSibling;
    struct DisplayTreeRuntimeNodeView *previousSibling;
    struct DisplayTreeRuntimeNodeView *firstChild;
    struct DisplayTreeRuntimeNodeView *parentNode;
} DisplayTreeRuntimeNodeView;
extern DisplayTreeResourceNodePrefixView *Graphics_GetDisplayResourceNode(u32 nodeResourceAddress, u32 nodeIndex);
extern u8 *Graphics_GetDisplayResourceEntry(u32 entryResourceAddress, u32 entryIndex);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
u8 *Graphics_BuildDisplayInstanceTree(u8 *storageCursor, u32 nodeResourceAddress, u32 entryResourceAddress, u16 resourceNodeIndex, u32 initialPaletteDestination, u32 *paletteDestinationEndOut)
{
    u32 paletteDestinationCursor = initialPaletteDestination;
    DisplayTreeResourceNodePrefixView *rootKeyframe;
    DisplayTreeResourceNodePrefixView *keyframeCursor;
    DisplayTreeResourceNodePrefixView *variantKeyframe;
    DisplayTreeRuntimeNodeView *previousSibling;
    u32 paletteBufferSize;
    DisplayTreeRuntimeNodeView *displayNode;
    previousSibling = 0;
    rootKeyframe = Graphics_GetDisplayResourceNode(nodeResourceAddress, resourceNodeIndex);
    goto ec;
eb:
    paletteBufferSize = 0;
    if (!rootKeyframe->skipPaletteBufferAllocation) {
        keyframeCursor = rootKeyframe;
        goto pc;
    pb:
        variantKeyframe = keyframeCursor;
        goto qc;
    qb:
        if (variantKeyframe->paletteEffectMode != 0) {
            u8 *displayEntry = Graphics_GetDisplayResourceEntry(entryResourceAddress, variantKeyframe->displayEntryIndex);
            if (displayEntry != 0) {
                if (paletteBufferSize < *displayEntry) paletteBufferSize = *displayEntry;
            }
        }
        variantKeyframe = Graphics_GetDisplayResourceNode(nodeResourceAddress, variantKeyframe->nextVariantKeyframeIndex);
    qc:
        if (variantKeyframe != 0) goto qb;
        keyframeCursor = Graphics_GetDisplayResourceNode(nodeResourceAddress, keyframeCursor->nextKeyframeIndex);
    pc:
        if (keyframeCursor != 0) goto pb;
    }
    paletteBufferSize <<= 1;
    displayNode = (DisplayTreeRuntimeNodeView *)storageCursor;
    MI_CpuFill8(storageCursor, 0, 0x3c);
    displayNode->resourceNodeIndex = resourceNodeIndex;
    if (paletteBufferSize == 0) {
        storageCursor += 0x3c;
    } else {
        u8 *paletteBufferStart = storageCursor + 0x3c;
        displayNode->paletteBufferAddress = (u32)paletteBufferStart;
        displayNode->paletteUploadDestination = paletteDestinationCursor;
        storageCursor = paletteBufferStart + paletteBufferSize;
        paletteDestinationCursor += paletteBufferSize;
    }
    displayNode->rootAnimationKeyframe = rootKeyframe;
    displayNode->alphaControlBits = 1;
    displayNode->nodeAlpha = 0x1f;
    if (rootKeyframe->firstChildNodeIndex != 0xffff) {
        u8 *childStorageStart = storageCursor;
        storageCursor = Graphics_BuildDisplayInstanceTree(storageCursor, nodeResourceAddress, entryResourceAddress, rootKeyframe->firstChildNodeIndex, paletteDestinationCursor, &paletteDestinationCursor);
        ((DisplayTreeRuntimeNodeView *)childStorageStart)->parentNode = displayNode;
        displayNode->firstChild = (DisplayTreeRuntimeNodeView *)childStorageStart;
    }
    if (previousSibling != 0) previousSibling->nextSibling = displayNode;
    displayNode->previousSibling = previousSibling;
    resourceNodeIndex = rootKeyframe->nextSiblingNodeIndex;
    previousSibling = displayNode;
    rootKeyframe = Graphics_GetDisplayResourceNode(nodeResourceAddress, resourceNodeIndex);
ec:
    if (rootKeyframe != 0) goto eb;
    *paletteDestinationEndOut = paletteDestinationCursor;
    return storageCursor;
}
