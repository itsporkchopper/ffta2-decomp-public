#include "types.h"
typedef struct { u32 a : 4; u32 b : 4; u32 c : 4; u32 d : 4; u32 e : 1; u32 f : 1; u32 g : 1; u32 h : 3; } W;
typedef struct { u32 f0, f4, f8, fc, f10; } E;
s32 BattleMapObject_CompareGroupEntryIndices(W **a, W **b)
{
    W *pa = *a;
    W *pb = *b;
    if (pa->h < pb->h) return -1;
    if (pa->h > pb->h) return 1;
    return 0;
}
