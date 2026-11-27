#include "types.h"

typedef struct MenuWidgetEntryPreviewStorage {
    u16 id;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u16 pad6;
    u8 rest[0x18];
} MenuWidgetEntryPreviewStorage;

typedef struct MenuWidgetEntryIdListView {
    u8 pad0[4];
    u16 ids[8];
    u32 pad14;
    u32 pad18;
} MenuWidgetEntryIdListView;

extern u8 gMenuWidgetResourceSource[];
extern s32 ClanPub_CopyEntryPrefixes(u32 a, MenuWidgetEntryPreviewStorage *buf, u32 n);
extern s32 MenuWidget_BuildEntryGroupSummary(u32 a, MenuWidgetEntryIdListView *s);
extern void MenuWidget_InitializeEntryPreview(MenuWidgetEntryPreviewStorage *e, u32 id);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);

typedef struct MenuWidgetEntryListFlagView { s32 b0 : 1; s32 b1 : 1; } MenuWidgetEntryListFlagView;

#pragma opt_strength_reduction off
#pragma opt_common_subs off
s32 MenuWidget_CollectEntryPreviews(u32 entrySourceKey, MenuWidgetEntryPreviewStorage *out)
{
    MenuWidgetEntryIdListView entryList;
    MenuWidgetEntryPreviewStorage entryPrefixes[4];
    MenuWidgetEntryPreviewStorage *prefixBase;
    u32 recordByteOffset;
    s32 entryCount;
    s32 entryIndex;
    MenuWidgetEntryPreviewStorage *destinationEntry;
    MenuWidgetEntryPreviewStorage *sourceEntry;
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
        destinationEntry->b2 = sourceEntry->b2;
        destinationEntry->b3 = sourceEntry->b3;
        destinationEntry->b4 = sourceEntry->b4;
        destinationEntry->b5 = sourceEntry->b5;
        MI_CpuCopy8(sourceEntry->rest, destinationEntry->rest, 0x18);
        entryIndex++;
    c1:
        if (entryIndex < entryCount) goto b1;
    } else {
        entryCount = MenuWidget_BuildEntryGroupSummary(entrySourceKey, &entryList);
        if (((MenuWidgetEntryListFlagView *)&entryList.pad14)->b1 != 0) entryCount = 1;
        ids = entryList.ids;
        goto c2;
    b2:
        MenuWidget_InitializeEntryPreview(out + entryIndex, ids[entryIndex]);
        entryIndex++;
    c2:
        if (entryIndex < entryCount) goto b2;
    }
    return entryCount;
}
