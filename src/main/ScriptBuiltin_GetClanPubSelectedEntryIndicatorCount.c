#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 ClanPub_GetSelectedEntryIndicatorCount(void);
s32 ScriptBuiltin_GetClanPubSelectedEntryIndicatorCount(S *s)
{
    s->f208 = ClanPub_GetSelectedEntryIndicatorCount();
    return 2;
}
