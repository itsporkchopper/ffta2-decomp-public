#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern void CameraCurve_InitFourPointMove(u8 *, u32, u32, u32);
void Battle_StartFourPointCameraMove(u32 destinationViewX, u32 destinationViewY, u32 stepCount)
{
    Battle_GetContext()->cameraMoveState = 2;
    CameraCurve_InitFourPointMove(Battle_GetContext()->cameraCurve, destinationViewX, destinationViewY, stepCount);
}
