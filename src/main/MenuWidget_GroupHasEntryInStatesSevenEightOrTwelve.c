#include "types.h"
typedef struct { u8 f0; u8 n; u16 f2; u16 ids[8]; u8 pad[8]; } S;
extern s32 MenuWidget_BuildEntryGroupSummary(u32 id, S *o);
extern s32 MenuWidget_IsEntryInStatesSevenEightOrTwelve(u32 id);
s32 MenuWidget_GroupHasEntryInStatesSevenEightOrTwelve(u32 id)
{
    S s;
    u16 *ids;
    s32 n;
    s32 i;
    n = MenuWidget_BuildEntryGroupSummary(id, &s);
    i = 0;
    ids = s.ids;
    goto cond;
body:
    if (MenuWidget_IsEntryInStatesSevenEightOrTwelve(ids[i]) != 0) return 1;
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
