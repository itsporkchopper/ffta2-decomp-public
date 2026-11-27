#include "types.h"

typedef struct Ent7c { u8 pad[0xd0]; u8 n; u8 p1[3]; u32 ptr[29]; } Ent7c;
typedef struct Sx {
    u8 pad0[0x82];
    u8 count;
    u8 idx;
    u8 pad1[0x8c - 0x84];
    u16 ids[20];
} Sx;

extern BOOL MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(u32 a);
extern void MenuGraphics_SetUnitStripEntryFlag(u32 a, s32 b);

#pragma opt_strength_reduction off
void ClanPub_UpdateSelectedEntryUnitStripFlags(Sx *a)
{
    Ent7c *e;
    s32 i = 0;
    s32 j;
    s32 n;
    goto cond;
body:
    if (MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(a->ids[i]) == 0) {
        e = (Ent7c *)((u8 *)a + i * 0x7c);
        n = e->n;
        if (n != 0) {
            j = 0;
            goto c2;
b2:
            if (e->ptr[j] != 0) {
                if (i == a->idx) {
                    MenuGraphics_SetUnitStripEntryFlag(e->ptr[j], 1);
                } else {
                    MenuGraphics_SetUnitStripEntryFlag(e->ptr[j], 0);
                }
            }
            j++;
c2:
            if (j < n) goto b2;
        }
    }
    i++;
cond:
    if (i < a->count) goto body;
}
#pragma opt_strength_reduction reset
