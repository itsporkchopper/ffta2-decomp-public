#include "types.h"
typedef struct { u8 p[0xa]; u16 f0 : 1; u16 f1 : 1; u16 f2 : 7; u16 f9 : 1; u16 f10 : 6; u8 q[0xc]; u16 h18; } O;
extern void *MenuWidget_GetSavedEntryRecord(u32 id);
extern s32 UnitList_CollectUnits(u32 a, u32 id, O **buf, u32 n);
extern void MenuWidget_RecountStateFilteredAssignedUnits(void);
void MenuWidget_ClearEntryUnitAssignments(u32 id)
{
    O *buf[6];
    s32 n, i, z;
    MenuWidget_GetSavedEntryRecord(id);
    n = UnitList_CollectUnits(1, id, buf, 6);
    i = z = 0;
    goto c;
b:
    buf[i]->h18 = z;
    buf[i]->f9 = 0;
    buf[i]->f1 = 0;
    i++;
c:
    if (i < n) goto b;
    MenuWidget_RecountStateFilteredAssignedUnits();
}
