#include "battle_context.h"
extern BattleControl gBattleControl;
extern BattleContext *Battle_GetContext(void);
extern void Graphics_SetMapRelativeViewMatrix(u32 offsetX, u32 offsetY, u16 rollAngle, s32 viewMatrixOut);
extern void BattleVisual_DrawDirectionCursor(u32 cursorState);
extern void BattleVisual_DrawActiveDisplays(u32 displayContext);
extern void UnitActorManager_UpdateProjectionCopies(void *manager);
extern void SpriteAnim_DrawAll(void *manager);
extern void UnitActorManager_DrawActorGroundEffects(void *manager);
void Battle_DrawTask(void)
{
    BattleContext *battleContext;
    if (Battle_GetContext() == 0 || (battleContext = gBattleControl.battleContext) == 0 || battleContext->unk_c934 == 1) return;
    Graphics_SetMapRelativeViewMatrix(battleContext->drawViewOffsetX, battleContext->drawViewOffsetY, battleContext->drawViewRollAngleIndex, 0);
    if (Battle_GetContext()->directionCursor != 0) BattleVisual_DrawDirectionCursor((u32)Battle_GetContext()->directionCursor);
    if (Battle_GetContext()->arrowCards.frame != 0) BattleVisual_DrawArrowCardInstances(&Battle_GetContext()->arrowCards);
    if (Battle_GetContext()->displayRuntime != 0) BattleVisual_DrawActiveDisplays((u32)Battle_GetContext()->displayRuntime);
    UnitActorManager_UpdateProjectionCopies((u8 *)&Battle_GetContext()->actorManager);
    SpriteAnim_DrawAll((u8 *)&Battle_GetContext()->spriteAnimManager);
    UnitActorManager_DrawActorGroundEffects((u8 *)&Battle_GetContext()->actorManager);
    UnitActorManager_DrawFrameSequences(&Battle_GetContext()->actorManager.frameSequenceState);
}
