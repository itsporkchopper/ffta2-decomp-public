#include "types.h"
extern u8 *Battle_GetContext(void);
extern void BattleVisual_AppendProjectedArrowCard(u8 *, u32, u32, u32, u32, u32, u32);
void Battle_AppendProjectedArrowCard(u32 a, u32 b, u32 c, u32 d, u16 e, u8 f)
{
    BattleVisual_AppendProjectedArrowCard(Battle_GetContext() + 0xc5e0, a, b, c, d, e, f);
}
