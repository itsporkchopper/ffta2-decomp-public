#include "types.h"
typedef struct {
    u16 h0;
    u16 h2;
    u8 b4;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 f3 : 1;
    u8 f4 : 1;
    u8 f5 : 1;
    u8 f6 : 1;
    u16 h6;
    u16 h8;
    u8 b0a;
    u8 b0b;
    u8 b0c;
} C;
extern C *SystemData_GetMenuMessageImageRecord(u32 id);
extern u32 EventScript_GetSavedEventState(void);
extern s32 SaveData_GetFlag(u32 v);
extern u32 SaveData_GetByteVariable(void);
extern u32 SaveData_GetCalendarMonth(void);
extern u32 SaveData_GetCalendarDayOfMonth(void);
extern s32 MenuWidget_EvaluateSavedByteChoices(s32 *a, s32 n);
s32 MenuWidget_EvaluateMessageImageConditions(u32 id)
{
    s32 a[6];
    s32 ok = 0;
    C *c;
    if (id >= 0x80) return 0;
    c = SystemData_GetMenuMessageImageRecord(id);
    if (c->h6 != 0) {
        if (EventScript_GetSavedEventState() < c->h6) return 0;
        ok = 1;
    }
    if (c->h0 != 0) {
        if (SaveData_GetFlag(c->h0) == 0) return 0;
        ok = 1;
    }
    if (c->h8 != 0) {
        if (SaveData_GetByteVariable() < c->b0a) return 0;
        ok = 1;
    }
    if (c->b0b != 0) {
        if (c->b0b != SaveData_GetCalendarMonth()) return 0;
        ok = 1;
    }
    if (c->b0c != 0) {
        if (c->b0c != SaveData_GetCalendarDayOfMonth()) return 0;
        ok = 1;
    }
    if (ok == 0) return 2;
    a[0] = c->f0;
    a[1] = c->f1;
    a[2] = c->f2;
    a[3] = c->f3;
    a[4] = c->f4;
    a[5] = c->f5;
    return MenuWidget_EvaluateSavedByteChoices(a, 6);
}
