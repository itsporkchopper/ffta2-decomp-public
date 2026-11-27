#include "types.h"
typedef struct { u8 *p; } G;
extern G gBattleControl;
extern u8 *Battle_GetContext(void);
extern void Graphics_SetMapRelativeViewMatrix(u32 a, u32 b, u16 c, s32 d);
extern void BattleVisual_DrawDirectionCursor(u32 a);
extern void BattleVisual_DrawArrowCardInstances(void *p);
extern void BattleVisual_DrawActiveDisplays(u32 a);
extern void UnitActorManager_UpdateProjectionCopies(void *p);
extern void SpriteAnim_DrawAll(void *p);
extern void UnitActorManager_DrawActorGroundEffects(void *p);
extern void UnitActorManager_DrawFrameSequences(void *p);
void Battle_DrawTask(void)
{
    u8 *g;
    if (Battle_GetContext() == 0 || (g = gBattleControl.p) == 0 || *(u16 *)(g + 0xc934) == 1) return;
    Graphics_SetMapRelativeViewMatrix(*(u32 *)(g + 0xc584), *(u32 *)(g + 0xc588), *(u32 *)(g + 0xc58c), 0);
    if (*(u32 *)(Battle_GetContext() + 0xc920) != 0) BattleVisual_DrawDirectionCursor(*(u32 *)(Battle_GetContext() + 0xc920));
    if (*(u32 *)(Battle_GetContext() + 0xc5e4) != 0) BattleVisual_DrawArrowCardInstances(Battle_GetContext() + 0xc5e0);
    if (*(u32 *)(Battle_GetContext() + 0xc924) != 0) BattleVisual_DrawActiveDisplays(*(u32 *)(Battle_GetContext() + 0xc924));
    UnitActorManager_UpdateProjectionCopies(Battle_GetContext() + 0x9db8);
    SpriteAnim_DrawAll(Battle_GetContext() + 0x3dec);
    UnitActorManager_DrawActorGroundEffects(Battle_GetContext() + 0x9db8);
    UnitActorManager_DrawFrameSequences(Battle_GetContext() + 0xc3e0);
}
