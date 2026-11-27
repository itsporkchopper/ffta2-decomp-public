#include "types.h"
typedef struct { u32 a : 4; u32 b : 4; u32 c : 4; u32 d : 4; u32 e : 1; u32 f : 1; u32 g : 1; u32 h : 3; } W;
extern W *BattleMapObject_GetTileDataRecordPool(void);
extern s32 BattleMapObject_CompareGroupEntryIndices(W **, W **);
extern void MATH_QSort(void *, u32, u32, void *, u32);
#pragma opt_lifetimes off
void BattleMapObject_ReindexGroupEntries(u32 idx)
{
    W *ptrs[8];
    W *w = BattleMapObject_GetTileDataRecordPool();
    s32 i, n;
    n = i = 0;
    goto c1;
b1:
    if (w->e != 0 && w->d == idx) {
        ptrs[n++] = w;
    }
    i++;
    w++;
c1:
    if (i < 0x18) goto b1;
    MATH_QSort(ptrs, n, 4, BattleMapObject_CompareGroupEntryIndices, 0);
    i = 0;
    goto c2;
b2:
    ptrs[i]->h = (u8)i;
    i++;
c2:
    if (i < n) goto b2;
}
