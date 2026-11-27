#include "types.h"
typedef struct { u8 type; } T;
extern T *SystemData_GetMenuEntryDefinition(u32 id);
extern void MenuWidget_TransitionEntryState(u32 id, u32 a, u32 b);
extern void MenuWidget_StartEntryGroupDayCountdown(u32 id, s32 f);
void MenuWidget_ApplyEntryStateOneTransition(u32 id)
{
    T *t = SystemData_GetMenuEntryDefinition(id);
    MenuWidget_TransitionEntryState(id, 1, 0);
    if (t->type != 3) return;
    MenuWidget_StartEntryGroupDayCountdown(id, 0);
}
