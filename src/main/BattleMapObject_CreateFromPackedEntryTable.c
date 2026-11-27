#include "types.h"

typedef struct {
    u32 b0 : 4;
    u32 b4 : 4;
    u32 b8 : 4;
    u32 b12 : 4;
    u32 b16 : 1;
    u32 b17 : 1;
    u32 b18 : 1;
    u32 b19 : 5;
    u32 b24 : 8;
} W;
typedef struct { u8 a, b, c, d; } E;
typedef struct { u8 pad[0x24]; E e[8]; } S;

extern W *BattleMapObject_AcquireTileDataRecord(void);
extern u8 *Battle_GetContext(void);
extern void BattleMapObject_CreateForTileData(u8 *a, W *w);

static inline void blk(E *e)
{
    W *w = BattleMapObject_AcquireTileDataRecord();
    w->b17 = 0;
    w->b18 = 0;
    w->b8 = e->a;
    w->b0 = e->b;
    w->b4 = e->c;
    w->b24 = e->d;
    w->b12 = 0;
    BattleMapObject_CreateForTileData(Battle_GetContext() + 0x328 + 0xc400, w);
}

void BattleMapObject_CreateFromPackedEntryTable(S *s)
{
    if (s->e[0].a != 0) blk(&s->e[0]);
    if (s->e[1].a != 0) blk(&s->e[1]);
    if (s->e[2].a != 0) blk(&s->e[2]);
    if (s->e[3].a != 0) blk(&s->e[3]);
    if (s->e[4].a != 0) blk(&s->e[4]);
    if (s->e[5].a != 0) blk(&s->e[5]);
    if (s->e[6].a != 0) blk(&s->e[6]);
    if (s->e[7].a != 0) blk(&s->e[7]);
}
