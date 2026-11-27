#include "types.h"
#pragma opt_propagation off
typedef struct { u8 a, b, c, d; } E;
typedef struct { u8 pad[0x1100c]; E e[1]; } G;
extern G *gBattleCurrentUnitAiRuntime;
s32 Array_CompareGridIndicesByRandomKey(u16 *a, u16 *b)
{
    E *pa = &gBattleCurrentUnitAiRuntime->e[*a];
    E *pb = &gBattleCurrentUnitAiRuntime->e[*b];
    if (pa->d < pb->d) return -1;
    if (pa->d > pb->d) return 1;
    return 0;
}
