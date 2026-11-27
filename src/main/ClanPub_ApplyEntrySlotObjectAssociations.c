#include "types.h"
typedef struct { u8 p[0xa]; u16 f0 : 1; u16 f1 : 1; u16 f2 : 7; u16 f9 : 1; u16 f10 : 6; u8 q[0xc]; u16 h18; } O;
extern void MenuWidget_RecountStateFilteredAssignedUnits(void);
void ClanPub_ApplyEntrySlotObjectAssociations(u16 v, O **arr, s32 n)
{
    s32 i = 0;
    goto c;
b:
    {
        O *o = arr[i];
        if (o != 0) {
            o->h18 = v;
            o->f9 = 1;
            if (i == 0) o->f1 = 1; else o->f1 = 0;
        }
    }
    i++;
c:
    if (i < n) goto b;
    MenuWidget_RecountStateFilteredAssignedUnits();
}
