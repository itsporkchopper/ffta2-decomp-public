#include "types.h"
typedef struct { u8 st : 4; u8 m : 3; u8 pad : 1; u8 b1; } R;
typedef struct { u8 p[0x21]; u8 b21; } T;
extern R *MenuWidget_GetSavedEntryRecord(u32 id);
extern T *SystemData_GetMenuEntryDefinition(u32 id);
extern void MenuWidget_UpdateEntryMappedFlagsAndBytes(u32 id, u32 v, s32 f);
extern void MenuWidget_TransitionEntryState(u32 id, u32 a, u32 b);
void MenuWidget_InitializeEntryGroupMemberDayCountdown(u32 id, u32 v, s32 c)
{
    R *r = MenuWidget_GetSavedEntryRecord(id);
    T *t = SystemData_GetMenuEntryDefinition(id);
    if (c != 0) MenuWidget_UpdateEntryMappedFlagsAndBytes(id, t->b21, 1);
    r->b1 = v;
    MenuWidget_TransitionEntryState(id, 3, 0);
    r->m = 1;
}
