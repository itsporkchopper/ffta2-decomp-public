#include "types.h"
typedef struct { u8 type; u8 p1[3]; u16 h4, h6, h8; u8 b10, b11, b12, b13; u16 h14; } T;
extern T *SystemData_GetMenuEntryDefinition(u32 id);
extern u32 EventScript_GetSavedEventState(u16 v);
extern u32 SaveData_GetFlag(u16 v);
extern u32 SaveData_GetByteVariable(u16 v);
extern u32 SaveData_GetCalendarMonth(u8 v);
extern u32 SaveData_GetCalendarDayOfMonth(u8 v);
extern u32 UnitRoster_HasLearnedAbility(u16 v, u32 f);
u32 MenuWidget_ClassifyEntryPrerequisites(u32 id)
{
    T *t;
    u32 flag;
    flag = 0;
    if (id >= 0x200) return 0;
    t = SystemData_GetMenuEntryDefinition(id);
    if (t->type == 5) return 0;
    if (t->h4 != 0) {
        if (EventScript_GetSavedEventState(t->h4) < t->h4) return 0;
        flag = 1;
    }
    if (t->h6 != 0) {
        if (SaveData_GetFlag(t->h6) == 0) return 0;
        flag = 1;
    }
    if (t->h8 != 0) {
        if (SaveData_GetByteVariable(t->h8) < t->b10) return 0;
        flag = 1;
    }
    if (t->b11 != 0) {
        if (t->b11 != SaveData_GetCalendarMonth(t->b11)) return 0;
        flag = 1;
    }
    if (t->b12 != 0) {
        if (t->b12 != SaveData_GetCalendarDayOfMonth(t->b12)) return 0;
        flag = 1;
    }
    if (t->h14 != 0) {
        if (UnitRoster_HasLearnedAbility(t->h14, 1) == 0) return 0;
        flag = 1;
    }
    return flag == 0 ? 2 : 1;
}
