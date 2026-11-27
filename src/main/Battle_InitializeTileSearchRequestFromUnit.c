#include "types.h"
typedef struct { s32 f0; s32 f4; s32 f8; s32 fc; u8 a; u8 b; u8 c; u8 d; u8 e[4]; s32 f18; s32 f1c; u8 items[1]; } S;
extern s32 Unit_GetProperty();
extern void BattleSlot_UpdateDerivedProperties();
extern s32 Unit_GetBattleSlotProperty();
extern void MI_CpuCopy8();
extern void MI_CpuFill8();
static inline BOOL chk(s32 h) { return (Unit_GetProperty(h, 8) & 1) != 0; }
void Battle_InitializeTileSearchRequestFromUnit(S *s, s32 h)
{
    Unit_GetProperty(h, 1);
    BattleSlot_UpdateDerivedProperties();
    MI_CpuCopy8(Unit_GetBattleSlotProperty(h, 0x45), s->e, 4);
    s->f18 = 0;
    s->c = Unit_GetBattleSlotProperty(h, 0x2e);
    s->d = Unit_GetBattleSlotProperty(h, 0x2f);
    MI_CpuFill8(s->items, 0xff, (s32)(s->a * s->b) * 6);
    s->f18 |= chk(h) ? 2 : 0;
}
