#include "clan_pub.h"

extern u8 gMenuWidgetResourceSource[];
extern s32 ClanPub_CopyEntryPrefixes(u32 windowId, ClanPubEntryPrefix *destination, u32 maxEntries);
extern s32 MenuWidget_BuildEntryGroupSummary(u32 entryId, MenuWidgetEntryGroupSummary *summary);
extern void MenuWidget_InitializeEntryPreview(MenuWidgetContentPreviewEntry *preview, u32 entryId);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void MI_CpuCopy8(void *src, void *dst, u32 byteCount);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
s32 MenuWidget_CollectEntryPreviews(u32 entrySourceKey, MenuWidgetContentPreviewEntry *out)
{
    MenuWidgetEntryGroupSummary entryList;
    ClanPubEntryPrefix entryPrefixes[CLAN_PUB_ENTRY_COUNT];
    ClanPubEntryPrefix *prefixBase;
    u32 recordByteOffset;
    s32 entryCount;
    s32 entryIndex;
    MenuWidgetContentPreviewEntry *destinationEntry;
    ClanPubEntryPrefix *sourceEntry;
    u32 zeroValue;
    u16 *ids;

    entryIndex = 0;
    if (*gMenuWidgetResourceSource == 2) {
        entryCount = ClanPub_CopyEntryPrefixes(entrySourceKey, entryPrefixes, 4);
        prefixBase = entryPrefixes;
        zeroValue = entryIndex;
        goto c1;
    b1:
        destinationEntry = out + entryIndex;
        sourceEntry = prefixBase + entryIndex;
        recordByteOffset = entryIndex << 5;
        MI_CpuFill8(destinationEntry, zeroValue, 0x20);
        *(u16 *)((u8 *)out + recordByteOffset) = *(u16 *)((u8 *)prefixBase + recordByteOffset);
        destinationEntry->messageOffset = sourceEntry->messageOffset;
        destinationEntry->indicatorCount = sourceEntry->indicatorCount;
        destinationEntry->unitCount = sourceEntry->nonzeroSlotCount;
        destinationEntry->animationVariant = sourceEntry->firstSlotEvaluationCode;
        MI_CpuCopy8(sourceEntry->slotUnits, destinationEntry->units, 0x18);
        entryIndex++;
    c1:
        if (entryIndex < entryCount) goto b1;
    } else {
        entryCount = MenuWidget_BuildEntryGroupSummary(entrySourceKey, &entryList);
        if (entryList.flags.additionalFlag != 0) entryCount = 1;
        ids = entryList.entryIds;
        goto c2;
    b2:
        MenuWidget_InitializeEntryPreview(out + entryIndex, ids[entryIndex]);
        entryIndex++;
    c2:
        if (entryIndex < entryCount) goto b2;
    }
    return entryCount;
}
