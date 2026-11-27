#include "types.h"
typedef struct { u8 b0, b1; } R;
extern R *MenuWidget_GetSavedEntryRecord(u32 id);
extern void *SystemData_GetMenuEntryDefinition(u32 id);
extern s32 MenuWidget_ResolveEntryDayCountdown(void *t, s32 f);
extern void MenuWidget_ApplyEntryStateOneTransition(u32 id);
extern void MenuWidget_TransitionEntryState(u32 id, u32 a, u32 b);
extern void MenuWidget_ClearTypeThreeSavedEntryRecord(u32 id);
void MenuWidget_ApplyEntryDayCountdown(u32 id, s32 flag)
{
    R *r = MenuWidget_GetSavedEntryRecord(id);
    s32 v = MenuWidget_ResolveEntryDayCountdown(SystemData_GetMenuEntryDefinition(id), flag);
    r->b1 = 0;
    if (v == 0) {
        MenuWidget_ApplyEntryStateOneTransition(id);
        return;
    }
    if (v == -1) {
        MenuWidget_TransitionEntryState(id, 0xd, 0);
        return;
    }
    if (v == -2) {
        MenuWidget_ClearTypeThreeSavedEntryRecord(id);
        return;
    }
    MenuWidget_TransitionEntryState(id, 9, 0);
    r->b1 = v;
}
