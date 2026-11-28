#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 ClanPub_GetSelectedEntryIndicatorCount(void);
s32 ScriptBuiltin_GetClanPubSelectedEntryIndicatorCount(void *vmContext, u32 functionId)
{
    S *s = vmContext;
    s->f208 = ClanPub_GetSelectedEntryIndicatorCount();
    return 2;
}
