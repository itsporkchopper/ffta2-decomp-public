#include "entry_data.h"
#include "clan_pub.h"

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u8 MenuWidget_GetEntryMessageOffset(u32 entryId);

void ClanPub_InitializeEntryPrefix(ClanPubEntryPrefix *entryPrefix, u32 entryId)
{
    MenuEntryDefinition *entryMetadata = SystemData_GetMenuEntryDefinition(entryId);
    if (entryId == 0) {
        return;
    }
    MI_CpuFill8(entryPrefix, 0, sizeof(ClanPubEntryPrefix));
    entryPrefix->entryId = entryId;
    entryPrefix->messageOffset = MenuWidget_GetEntryMessageOffset(entryId);
    entryPrefix->indicatorCount = entryMetadata->indicatorCount;
}
