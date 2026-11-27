#include "types.h"

typedef struct T { u8 p0[2]; u8 b2; u8 b3; u8 b4; u8 b5; u8 p6[0x16]; } T;
typedef struct E { u8 type; u8 f1; u16 w2; u8 p4[4]; u8 id[4]; } E;
extern T *Auction_GetGroupRecord(s32);
extern E *Auction_GetAssignmentGroupData(s32);
extern u32 EventScript_GetSavedEventState(void);
extern s32 WorldMap_IsAreaEntryEnabled(s32);

#define APPLY(k) \
    if (e->id[k] != 0 && WorldMap_IsAreaEntryEnabled(e->id[k]) != 0) { \
        T *t = &tb[e->id[k]]; \
        *o1 += t->b5; \
        *o2 += t->b4; \
        *o3 += t->b3; \
        *o4 += t->b2; \
    }

void AuctionSub_ComputeTypeByteTotals(s32 a, u8 *o1, u8 *o2, u8 *o3, u8 *o4)
{
    T *tb;
    u32 cur;
    s32 i;
    E *e;
    s32 ok;
    *o1 = 0;
    *o2 = 0;
    *o3 = 0;
    *o4 = 0;
    tb = Auction_GetGroupRecord(0);
    cur = EventScript_GetSavedEventState();
    i = 0;
    goto cond;
body:
    {
        e = Auction_GetAssignmentGroupData(i);
        if (e->type != a) goto next;
        ok = 0;
        if (e->w2 != 0) {
            if (cur >= e->w2) ok = 1;
        }
        if (e->f1 != 0) {
            if (WorldMap_IsAreaEntryEnabled(e->f1) != 0) ok = 1;
        }
        if (ok == 0) return;
        APPLY(0)
        APPLY(1)
        APPLY(2)
        APPLY(3)
        return;
    }
next:
    i++;
cond:
    if (i < 8) goto body;
}
