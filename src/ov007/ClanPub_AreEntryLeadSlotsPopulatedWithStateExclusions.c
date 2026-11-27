#include "types.h"

typedef struct Ent7c { u32 w0; u8 n; u8 p1[3]; u32 ptr[29]; } Ent7c;
typedef struct Sx {
    u8 pad0[0x82];
    u8 count;
    u8 idx;
    u8 pad1[0x8c - 0x84];
    u16 ids[20];
    u8 pad2[0xcc - 0xb4];
    Ent7c ents[1];
} Sx;

extern BOOL MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(u32 a);

#pragma opt_strength_reduction off
BOOL ClanPub_AreEntryLeadSlotsPopulatedWithStateExclusions(Sx *a)
{
    s32 i = 0;
    goto cond;
body:
    if (MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(a->ids[i]) == 0) {
        if (a->ents[i].n == 0) {
            return 0;
        }
        if (a->ents[i].ptr[0] == 0) {
            return 0;
        }
    }
    i++;
cond:
    if (i < a->count) goto body;
    return 1;
}
#pragma opt_strength_reduction reset
