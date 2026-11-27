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

extern void ClanPub_AssociateSlotObjectsWithEntry(u32 id, u32 *p, u32 n);
extern void ClanPub_RequestSelectedEntryUnitSelection(Sx *a);

#pragma opt_strength_reduction off
void ClanPub_ApplyEntrySlotAssociations(Sx *a, s32 flag)
{
    E *e;
    s32 i = 0;
    goto cond;
body:
    e = &a->ents[i];
    if (e->n != 0) {
        ClanPub_AssociateSlotObjectsWithEntry(e->id, e->ptr, 6);
    }
    i++;
cond:
    if (i < a->count) goto body;
    if (flag == 0) {
        return;
    }
    ClanPub_RequestSelectedEntryUnitSelection(a);
}
#pragma opt_strength_reduction reset
