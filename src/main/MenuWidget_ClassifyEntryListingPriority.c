#include "types.h"
#pragma opt_lifetimes off
typedef struct { u8 st : 4; u8 hi : 4; u8 b1; u8 b2; } R;
typedef struct { u8 type; u8 pad[0xc]; u8 b0d; } T;
typedef struct { u8 type, flag, th; } E;
extern const E gMenuWidgetEntryListingPriorityRuleStorage[];
extern R *MenuWidget_GetSavedEntryRecord(u32 id);
extern T *SystemData_GetMenuEntryDefinition(u32 id);
extern BOOL MenuWidget_EntryMatchesSavedByteChoices(u32 id);
extern s32 SaveData_GetFlag(u16 id);
u32 MenuWidget_ClassifyEntryListingPriority(u32 id)
{
    u32 i;
    R *r;
    T *t;
    const E *e;
    r = MenuWidget_GetSavedEntryRecord(id);
    t = SystemData_GetMenuEntryDefinition(id);
    if (t->type != 1 && t->type != 2) return 8;
    if (r->st != 1 && r->st != 2) goto r8;
    if (MenuWidget_EntryMatchesSavedByteChoices(id) != 0) goto ok;
    return 8;
r8:
    return 8;
ok:
    i = 0;
    goto cond;
body:
    e = &gMenuWidgetEntryListingPriorityRuleStorage[i];
    if (t->type == e->type) {
        if (e->flag != 0 || SaveData_GetFlag(id + 0x2e0) == 0) {
            if (e->th == 0xff) goto found;
            if (r->st != 2) goto found;
            if ((s32)(t->b0d - r->b1) >= e->th) goto next;
found:
            return i;
        }
    }
next:
    i = (u8)(i + 1);
cond:
    if (i < 6) goto body;
    return 7;
}
