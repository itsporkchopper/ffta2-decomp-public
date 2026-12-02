#include "types.h"
typedef struct E {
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
} E;
extern E *Graphics_GetDisplayResourceNode(u32 nodeResourceAddress, u32 i);
extern u8 *Graphics_GetDisplayResourceEntry(u32 entryResourceAddress, u32 i);
s32 Graphics_CalculateDisplayTreeStorageSize(u32 nodeResourceAddress, u32 entryResourceAddress, u32 resourceNodeIndex, u32 paletteBytesOnly)
{
E *rootKeyframe;
E *keyframeCursor;
E *variantKeyframe;
s32 storageSize;
u32 maxEntryValue;
    storageSize = 0;
    rootKeyframe = Graphics_GetDisplayResourceNode(nodeResourceAddress, resourceNodeIndex);
    goto ec;
eb:
    {
        maxEntryValue = 0;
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
                    if (maxEntryValue < *displayEntry) maxEntryValue = *displayEntry;
                }
            }
            variantKeyframe = Graphics_GetDisplayResourceNode(nodeResourceAddress, variantKeyframe->nextVariantKeyframeIndex);
        qc:
            if (variantKeyframe != 0) goto qb;
            keyframeCursor = Graphics_GetDisplayResourceNode(nodeResourceAddress, keyframeCursor->nextKeyframeIndex);
        pc:
            if (keyframeCursor != 0) goto pb;
        }
        if (paletteBytesOnly == 0) storageSize += 0x3c;
        storageSize += maxEntryValue * 2;
        if (rootKeyframe->firstChildNodeIndex != 0xffff) storageSize += Graphics_CalculateDisplayTreeStorageSize(nodeResourceAddress, entryResourceAddress, rootKeyframe->firstChildNodeIndex, paletteBytesOnly);
        rootKeyframe = Graphics_GetDisplayResourceNode(nodeResourceAddress, rootKeyframe->nextSiblingNodeIndex);
    }
ec:
    if (rootKeyframe != 0) goto eb;
    return storageSize;
}
