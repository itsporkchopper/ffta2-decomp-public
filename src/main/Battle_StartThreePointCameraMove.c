#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern void CameraCurve_InitThreePointMove(u8 *, u32, u32, u32);
void Battle_StartThreePointCameraMove(u32 destinationViewX, u32 destinationViewY, u32 stepCount)
{
    Battle_GetContext()->cameraMoveState = 1;
    CameraCurve_InitThreePointMove(Battle_GetContext()->cameraCurve, destinationViewX, destinationViewY, stepCount);
}
