#include "types.h"
typedef struct { u32 a : 4; u32 b : 4; u32 c : 4; u32 d : 4; u32 e : 1; u32 f : 1; u32 g : 1; u32 h : 3; } W;
typedef struct { u32 f0, f4, f8, fc, f10; } E;
extern W *BattleMapObject_GetTileDataRecordPool(void);
void BattleMapObject_CountActiveEntriesByGroup(u8 *p0, u8 *p1, u8 *p2)
{
    W *w = BattleMapObject_GetTileDataRecordPool();
    u8 n1;
    u8 n2;
    s32 i;
    i = n1 = n2 = 0;
    goto cond;
body:
    if (w->e != 0) {
        if (w->d != 1) {
            if (w->d == 2) n2++;
        } else {
            n1++;
        }
    }
    i++;
    w++;
cond:
    if (i < 0x18) goto body;
    *p0 = n1;
    *p1 = n2;
    *p2 = n1;
}
