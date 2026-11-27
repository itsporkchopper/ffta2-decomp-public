#pragma opt_lifetimes off
#include "types.h"
#pragma opt_loop_invariants off

typedef struct Ent {
    u32 key;
    u32 count;
    u32 vals[6];
} Ent;

extern Ent gClanPubEvaluationGroupCompatibilityRecords[];
extern u32 Unit_GetProperty(u32 a, u32 b);

#pragma opt_strength_reduction off
BOOL ClanPub_UnitMatchesEvaluationGroup(u32 a, u32 key)
{
    u32 v;
    u32 i;
    u32 z;
    u32 j;
    Ent *p;
    if (a == 0) {
        return 0;
    }
    v = Unit_GetProperty(a, 6);
    if (v == key) {
        return 1;
    }
    i = z = 0;
    goto cond;
body:
    p = &gClanPubEvaluationGroupCompatibilityRecords[i];
    if (key == p->key) {
        j = z;
        goto c2;
b2:
        if (v == p->vals[j]) {
            return 1;
        }
        j++;
c2:
        if (j < p->count) goto b2;
    }
    i++;
cond:
    if (i < 2) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset

#pragma opt_loop_invariants reset
