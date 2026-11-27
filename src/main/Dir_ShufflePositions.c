#include "types.h"
typedef struct { u8 a; u8 b; u8 pad[2]; s32 v; } E;
typedef struct { u8 a, b; } Pr;
extern void *__alloca(u32 n);
extern s32 Rand_NextU32(s32 a);
extern s32 Dir_CompareShuffleKeys(E *a, E *b);
extern void Array_SortRecordsWithWorkspace(void *buf, void *base, s32 size, s32 n, s32 (*cmp)(E *, E *));
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void Dir_ShufflePositions(u8 *arr, s32 n) {
    u8 work[104];
    E *tmp;
    s32 i;
    tmp = (E *)__alloca(n * 8);
    i = 0;
    goto c1;
b1:
    tmp[i].v = Rand_NextU32(0);
    *(Pr *)&tmp[i] = ((Pr *)arr)[i];
    i++;
c1:
    if (i < n) goto b1;
    Array_SortRecordsWithWorkspace(work, tmp, 8, n, Dir_CompareShuffleKeys);
    i = 0;
    goto c2;
b2:
    *(Pr *)&((Pr *)arr)[i] = *(Pr *)&tmp[i];
    i++;
c2:
    if (i < n) goto b2;
}
