#include "types.h"
typedef struct { u8 p[0xa]; u16 f0 : 1; u16 f1 : 1; u16 f2 : 7; u16 f9 : 1; u16 f10 : 6; u8 q[0xc]; u16 h18; } O;
extern void MenuWidget_RecountStateFilteredAssignedUnits(void);
void ClanPub_ApplyEntrySlotObjectAssociations(u16 v, O **slotObjects, s32 objectCount)
{
    s32 i = 0;
    goto c;
b:
    {
        O *slotObject = slotObjects[i];
        if (slotObject != 0) {
            slotObject->h18 = v;
            slotObject->f9 = 1;
            if (i == 0) slotObject->f1 = 1; else slotObject->f1 = 0;
        }
    }
    i++;
c:
    if (i < objectCount) goto b;
    MenuWidget_RecountStateFilteredAssignedUnits();
}
