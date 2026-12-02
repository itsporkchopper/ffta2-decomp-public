#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
void Battle_SetSpriteDepthOffset(s32 depthOffset)
{
    Battle_GetContext()->spriteAnimManager.depthOffset = depthOffset;
}
