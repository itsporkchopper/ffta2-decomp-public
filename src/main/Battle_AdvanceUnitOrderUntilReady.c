#include "types.h"

#pragma opt_strength_reduction off

typedef struct O {
    u32 id;
    s16 h4;
    u8 b6, b7, b8, b9, ba;
    u8 pad[1];
} O;

extern void Battle_SortUnitOrderRecords(O *o, s32 n);
extern s32 Battle_IsUnitOrderEntryReady(O *o);
extern void Battle_AdvanceUnitOrderReadiness(O *o, s32 f);

void Battle_AdvanceUnitOrderUntilReady(O *o, s32 n, s32 f)
{
    s32 i, k, j;

    for (;;) {
        Battle_SortUnitOrderRecords(o, n);
        if (Battle_IsUnitOrderEntryReady(o) != 0) {
            if (o->ba != 0) {
                o->ba = 0;
                return;
            }
            if (o->b9 != 0) o->b9 = 0;
            return;
        }
        k = 1;
        i = 1;
        goto c1;
b1:
        if (Battle_IsUnitOrderEntryReady(&o[i]) != 0) {
            k = 0;
            goto e1;
        }
        i++;
c1:
        if (i < n) goto b1;
e1:
        if (k == 0) continue;
        j = 0;
        goto c2;
b2:
        Battle_AdvanceUnitOrderReadiness(&o[j], f);
        j++;
c2:
        if (j < n) goto b2;
    }
}
