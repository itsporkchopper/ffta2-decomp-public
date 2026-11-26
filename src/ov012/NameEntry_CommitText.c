#include "types.h"

extern u8 *SaveData_GetMetadata(void);
extern s32 NameEntry_IsBlankSlotCode(u32);
extern void Text_Concat(u8 *, u8 *, u8 *);

#pragma opt_strength_reduction off
void NameEntry_CommitText(u8 *o)
{
    u8 *t;
    s32 i;
    s32 j;
    if (o[0x85] == 0) return;
    switch (o[0x84]) {
    case 0:
        t = SaveData_GetMetadata() + 0x2c;
        break;
    case 1:
        t = SaveData_GetMetadata() + 0x18;
        break;
    }
    i = 0;
    goto c1;
b1:
    if (NameEntry_IsBlankSlotCode(*(u8 *)(o + i * 2 + 0x90)) == 0) goto d1;
    i++;
c1:
    if (i < o[0x85]) goto b1;
d1:
    j = o[0x85] - 1;
    goto c2;
b2:
    if (NameEntry_IsBlankSlotCode(*(u8 *)(o + j * 2 + 0x90)) == 0) goto d2;
    j--;
c2:
    if (j >= 0) goto b2;
d2:
    if (i > j) return;
    *t = 0;
    goto c3;
b3:
    Text_Concat(t, t, o + 0x90 + i * 2);
    i++;
c3:
    if (i <= j) goto b3;
}
