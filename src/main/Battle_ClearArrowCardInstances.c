#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

void Battle_ClearArrowCardInstances(void)
{
    Battle_GetContext()->arrowCards.cardCount = 0;
}
