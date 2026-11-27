#include "types.h"

typedef struct E {
    u16 id;
    u8 pad2[2];
    u8 n;
    u8 f5;
    u8 pad6[2];
    u32 ptr[6];
    u8 padx[0x7c - 0x20];
} E;
typedef struct Sx {
    u8 pad0[0x82];
    u8 count;
    u8 idx;
    u8 pad1[0x8c - 0x84];
    u16 ids[10];
    u8 pad5[0xa8 - 0xa0];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 b5 : 1;
    u8 pad3[0xcc - 0xac];
    E ents[1];
} Sx;

extern BOOL MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(u32 a);

#pragma opt_strength_reduction off
u8 ClanPub_FindEntryIndexWithoutLeadSlotWithStateExclusions(Sx *a)
{
    s32 i = 0;
    goto cond;
body:
    if (MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(a->ids[i]) == 0) {
        if (a->ents[i].n == 0) {
            return i;
        }
        if (a->ents[i].ptr[0] == 0) {
            return i;
        }
    }
    i++;
cond:
    if (i < a->count) goto body;
    return 0xff;
}
#pragma opt_strength_reduction reset
