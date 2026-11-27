#include "types.h"
typedef struct { u8 lo : 4; u8 f : 3; u8 b1; } R;
extern struct { u8 n; u8 p[3]; u8 q; } gMenuWidgetDeferredCountdownEntryCount;
extern u16 gMenuWidgetDeferredCountdownEntryIds[];
extern R *MenuWidget_GetSavedEntryRecord(u32 id);
extern void ClanPub_ApplyEntrySlotObjectAssociations(u32 id, u32 a, u32 b);
extern void *SystemData_GetTable(s32 n);
extern void MenuWidget_InitializeEntryGroupCountdown(u32 id, u32 v);
void ClanPub_AssociateEntrySlotObjectsAndRefreshState(u32 id, u32 a, u32 b)
{
    R *r = MenuWidget_GetSavedEntryRecord(id);
    if (a == 0 || b == 0) return;
    ClanPub_ApplyEntrySlotObjectAssociations(id, a, b);
    if (SystemData_GetTable(11) != 0) {
        MenuWidget_InitializeEntryGroupCountdown(id, 1);
        return;
    }
    gMenuWidgetDeferredCountdownEntryIds[gMenuWidgetDeferredCountdownEntryCount.n] = id;
    gMenuWidgetDeferredCountdownEntryCount.n++;
    if (r->b1 <= 1) r->b1 = 2;
}
