#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#include "types.h"
typedef struct { u16 h; u8 b2; u8 b3; } Q;
extern s16 gMenuWidgetEntryStateOrderCache[];
extern struct { u8 n; u8 p[11]; } gMenuWidgetDeferredCountdownEntryCount;
extern u16 gMenuWidgetDeferredCountdownEntryIds[];
extern u8 gMenuWidgetEntryOrderCompactionPending[];
extern u8 *SaveData_GetMainBlock(void);
extern void *SystemData_GetTable(s32 n);
extern void MenuWidget_InitializeEntryGroupCountdown(u32 id, u32 v);
extern void MenuWidget_AdvanceAllEntryCalendarStates(void);
extern void MenuWidget_RefreshEntryConditionState(u32 id);
extern void MenuWidget_UpdateEntryMappedFlagsAndBytes(u32 a, u32 b, u32 c);
extern void MenuWidget_CompactSavedEntryStateOrders(u32 i);
extern void MenuWidget_RecountTypeOneAndTwoStateFilteredEntries(void);
extern void MenuWidget_RecountStateFilteredAssignedUnits(void);
void MenuWidget_ProcessDeferredEntryStateUpdates(void)
{
    u32 i;
    u8 *p = SaveData_GetMainBlock() + 0x390 + 0x3000;
    u32 z;
    if (SystemData_GetTable(11) == 0) return;
    i = 0;
    goto c0;
b0:
    gMenuWidgetEntryStateOrderCache[i] = -1;
    i++;
c0:
    if ((s32)i < 4) goto b0;
    if (gMenuWidgetDeferredCountdownEntryCount.n != 0) {
        i = 0;
        goto c1;
b1:
        MenuWidget_InitializeEntryGroupCountdown(gMenuWidgetDeferredCountdownEntryIds[i], 1);
        i++;
c1:
        if ((s32)i < gMenuWidgetDeferredCountdownEntryCount.n) goto b1;
        gMenuWidgetDeferredCountdownEntryCount.n = 0;
    }
    i = 0;
    if (p[2] != 0) {
        goto c2;
b2:
        MenuWidget_AdvanceAllEntryCalendarStates();
        i++;
c2:
        if ((s32)i < p[2]) goto b2;
        p[2] = 0;
    } else {
        goto c3;
b3:
        MenuWidget_RefreshEntryConditionState((u16)i);
        i++;
c3:
        if ((s32)i < 0x200) goto b3;
    }
    if (p[3] != 0) {
        Q *q;
        i = 0;
        goto c4;
b4:
        q = (Q *)(p + 4);
        MenuWidget_UpdateEntryMappedFlagsAndBytes(q[i].h, q[i].b2, q[i].b3);
        i++;
c4:
        if ((s32)i < p[3]) goto b4;
        p[3] = 0;
    }
    i = z = 0;
    goto c5;
b5:
    if (gMenuWidgetEntryOrderCompactionPending[i] != 0) {
        MenuWidget_CompactSavedEntryStateOrders((u8)i);
        gMenuWidgetEntryOrderCompactionPending[i] = z;
    }
    i++;
c5:
    if ((s32)i < 4) goto b5;
    MenuWidget_RecountTypeOneAndTwoStateFilteredEntries();
    MenuWidget_RecountStateFilteredAssignedUnits();
}
