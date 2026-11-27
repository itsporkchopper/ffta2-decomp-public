#include "types.h"
typedef struct { u8 lo : 4; u8 f : 3; u8 b1; } R;
extern R *MenuWidget_GetSavedEntryRecord(u32 id);
extern void MenuWidget_ProcessExpiredEntryGroupCountdown(u32 id, u32 v);
void MenuWidget_ExpireEntryGroupCountdownForEvaluation(u32 id, u8 v)
{
    R *r = MenuWidget_GetSavedEntryRecord(id);
    r->b1 = 0;
    if (v != 0) r->f = v;
    MenuWidget_ProcessExpiredEntryGroupCountdown(id, 0);
}
