#include "types.h"
typedef struct { u8 a; u8 b; u8 pad[2]; u32 flags; u8 c; } W;
extern u32 Unit_GetBattleSlotProperty(void *o, s32 k);
extern s32 func_02090384(W *w, u32 x, u32 y);
extern void Map_TileToWorldPosition(s16 *a, s16 *b, s16 *c, u32 x, u32 bb, u32 y);
extern s32 func_02062208(void *o);
extern s32 func_02090ae8(void);
extern s32 func_02065fcc(void *o);
extern void *UnitActor_GetUnit(void *o);
extern s32 Unit_TestFlag(void *o, s32 k);

void UnitActor_SyncTilePlacement(u8 *o)
{
    W w;
    u32 x = (u8)Unit_GetBattleSlotProperty(*(void **)(o + 0xc), 0x2e);
    u32 y = (u8)Unit_GetBattleSlotProperty(*(void **)(o + 0xc), 0x2f);
    if (func_02090384(&w, x, y) != 0) {
        Map_TileToWorldPosition((s16 *)(o + 0x30), (s16 *)(o + 0x32), (s16 *)(o + 0x34), x, w.b, y);
        if (w.flags & 0x40) {
            *(s16 *)(o + 0x32) = *(s16 *)(o + 0x32) - ((w.c << 4) >> 1);
        }
        if (w.flags & 0x2) {
            if (func_02062208(*(void **)(o + 0xc)) != 0) {
                *(s16 *)(o + 0x32) = *(s16 *)(o + 0x32) - 0x10;
            }
        }
    }
    if (func_02090ae8() == 0) {
        if (func_02065fcc(o) != 0) {
            *(u16 *)(o + 0xda) |= 4;
        } else {
            *(u16 *)(o + 0xda) &= ~4;
        }
    }
    if (Unit_TestFlag(UnitActor_GetUnit(o), 0xb) != 0) {
        *(u16 *)(o + 0xda) |= 0x100;
    }
}
