#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
void Battle_AppendProjectedArrowCard(s32 worldX, s32 worldHeight, s32 worldZ, u32 alpha, u16 rotation, u32 orientationIndex)
{
    /* The ARM9 word argument contains the orientation in its first byte. */
    BattleVisual_AppendProjectedArrowCard(&Battle_GetContext()->arrowCards,
        worldX, worldHeight, worldZ, alpha, rotation,
#ifdef __MWERKS__
        *(const u8 *)&orientationIndex
#else
        (u8)orientationIndex
#endif
    );
}
