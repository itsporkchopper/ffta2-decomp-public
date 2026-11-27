#include "types.h"

extern u8 *SystemData_GetMenuEntryDefinition(u32 id);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u8 MenuWidget_GetEntryMessageOffset(u32 id);

void ClanPub_InitializeEntryPrefix(u8 *out, u32 id)
{
    u8 *entryMetadata = SystemData_GetMenuEntryDefinition(id);
    if (id == 0) {
        return;
    }
    MI_CpuFill8(out, 0, 0x20);
    *(u16 *)out = id;
    out[2] = MenuWidget_GetEntryMessageOffset(id);
    out[3] = entryMetadata[0x29];
}
