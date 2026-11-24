#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
extern s8 data_021318a6;
extern int func_020e88e8(int);
extern u32 func_020e89b4(s32);
extern u32 func_020e8a70(s32);
extern int func_020e8b6c(void);
extern u32 Rand_NextU32(s32);
extern void Auction_SwapBidderOrderEntries(void *, int, int);

typedef struct { s8 id; u8 pad[3]; s32 val; } T;
typedef struct {
    u8 pad0[0x12];
    s8 n12;
    s8 n13;
    u8 pad14[4];
    struct { s8 used; u8 pad[15]; } slot[16];
} E;

void Auction_BuildBidderOrderWithRandomTies(void)
{
    int sp;
    T *t;
    int n, j, i, k;
    T *nx;

    t = (T *)(gAuction.p + 0x124 + 0x800);
    sp = func_020e88e8(data_021318a6);
    if (func_020e8a70(func_020e89b4(data_021318a6)) != 0) sp = 0x20;
    i = 0;
    goto init_test;
init_body:
    t[i].id = -1;
    t[i].val = 0;
    i++;
init_test:
    if (i < 6) goto init_body;

    i = 0;
    goto rows_test;
rows_body:
    {
        E *e = (E *)(gAuction.p + 0x114 + i * 0x118);
        n = e->n12;
        j = 0;
        goto slots_test;
slots_body:
        if (e->slot[j].used != 0) n++;
        j++;
slots_test:
        if (j < 16) goto slots_body;
        t[i].id = e->n13;
        t[i].val = n;
    }
    i++;
rows_test:
    if (i < func_020e8b6c()) goto rows_body;

    i = 0;
    goto outer_test;
outer_body:
    j = i + 1;
    goto inner_test;
inner_body:
    if (t[i].val > t[j].val) goto inner_next;
    if (t[i].val == t[j].val) {
        if (sp != t[i].id) {
            if (sp == t[j].id) {
                Auction_SwapBidderOrderEntries(t, i, j);
            } else if (t[i].id != 0x20) {
                if (t[j].id == 0x20) {
                    Auction_SwapBidderOrderEntries(t, i, j);
                } else if (Rand_NextU32(0) & 1) {
                    Auction_SwapBidderOrderEntries(t, i, j);
                }
            }
        }
    } else {
        Auction_SwapBidderOrderEntries(t, i, j);
    }
inner_next:
    j++;
inner_test:
    if (j < func_020e8b6c()) goto inner_body;
    i++;
outer_test:
    if (i < func_020e8b6c()) goto outer_body;

    if (*(s32 *)(gAuction.p + 0x9f0) == 0) return;
    i = 0;
    goto c4;
b4:
    if (t[i].id == 0x20) {
        j = i;
        goto c4j;
b4j:
        k = j + 1;
        nx = &t[k];
        t[j].id = nx->id;
        t[j].val = nx->val;
        j = k;
        nx->id = -1;
        nx->val = 0;
c4j:
        if (j < func_020e8b6c() - 1) goto b4j;
    }
    i++;
c4:
    if (i < func_020e8b6c()) goto b4;
    (&t[func_020e8b6c()])[-1].id = 0x20;
    (&t[func_020e8b6c()])[-1].val = 0;
}
