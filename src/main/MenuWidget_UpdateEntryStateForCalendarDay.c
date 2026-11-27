#include "types.h"
typedef struct { u8 lo : 4; u8 f : 3; u8 b1; } R;
typedef struct { u8 p0[0xb]; u8 b0b; u8 b0c; u8 b0d; u8 p1[2]; u8 b10; u8 b11; u8 b12; } C;
typedef struct { u8 a[28]; } B;
extern R *MenuWidget_GetSavedEntryRecord(u32 id);
extern C *SystemData_GetMenuEntryDefinition(u32 id);
extern s32 MenuWidget_HasNonzeroEntryRecordResultCode(R *r);
extern u32 SaveData_GetCalendarMonth(void);
extern u32 SaveData_GetCalendarDayOfMonth(void);
extern void MenuWidget_ApplyEntryDayCountdown(u32 id, u32 v);
extern void MenuWidget_BuildEntryGroupSummaryFromRecords(u32 id, void *o);
extern void MenuWidget_ApplyEntryGroupStateFourTransition(u32 id);
extern void MenuWidget_ProcessExpiredEntryGroupCountdown(u32 id, u32 v);
extern void MenuWidget_ApplyEntryStateOneTransition(u32 id);
void MenuWidget_UpdateEntryStateForCalendarDay(u32 id)
{
    R *r = MenuWidget_GetSavedEntryRecord(id);
    C *c = SystemData_GetMenuEntryDefinition(id);
    u16 buf[14];
    s32 ch;
    u32 v;
    if (r->b1 != 0) r->b1 = r->b1 - 1;
    if (r->b1 != 0) return;
    switch (r->lo) {
    case 1:
        ch = 0;
        if (MenuWidget_HasNonzeroEntryRecordResultCode(r) == 0) return;
        if (c->b0b != 0) {
            if (c->b0b != SaveData_GetCalendarMonth()) ch = 1;
        }
        if (c->b0c != 0) {
            if (c->b0c != SaveData_GetCalendarDayOfMonth()) ch = 1;
        }
        if (ch == 0) return;
        v = c->b11;
        if (v == 0xfd) v = c->b12;
        if (v != 0xff) return;
        MenuWidget_ApplyEntryDayCountdown(id, 0);
        return;
    case 2:
        if (c->b0d == 0) return;
        MenuWidget_ApplyEntryDayCountdown(id, 0);
        return;
    case 3:
        MenuWidget_BuildEntryGroupSummaryFromRecords(id, buf);
        c = SystemData_GetMenuEntryDefinition(buf[1]);
        if (c->b10 == 0) return;
        MenuWidget_ApplyEntryGroupStateFourTransition(id);
        return;
    case 7:
        MenuWidget_ProcessExpiredEntryGroupCountdown(id, 0);
        return;
    case 9:
        MenuWidget_ApplyEntryStateOneTransition(id);
        break;
    default:
        break;
    }
}
