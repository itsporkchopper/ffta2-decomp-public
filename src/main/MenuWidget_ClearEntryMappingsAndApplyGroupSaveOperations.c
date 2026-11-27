#include "types.h"
typedef struct { u8 p[3]; u8 b3; } R;
extern R *func_020f21b8(u32 id);
extern void *func_020cb288(u32 id);
extern void MenuWidget_UpdateEntryMappedFlagsAndBytes(u32 id, u32 v, s32 f);
extern void MenuWidget_PackEntryGroupSaveOperations(u32 id, void *buf);
extern void MenuWidget_ApplyPackedEntryGroupSaveOperations(void *buf, s32 f);
void MenuWidget_ClearEntryMappingsAndApplyGroupSaveOperations(u32 id, s32 flag, s32 c)
{
    u8 buf[0x24];
    R *r = func_020f21b8(id);
    func_020cb288(id);
    MenuWidget_UpdateEntryMappedFlagsAndBytes(id, r->b3, 0);
    if (c == 0) return;
    MenuWidget_PackEntryGroupSaveOperations(id, buf);
    MenuWidget_ApplyPackedEntryGroupSaveOperations(buf, flag);
}
