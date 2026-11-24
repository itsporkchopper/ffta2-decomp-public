#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern void CameraCurve_InitThreePointMove(u8 *, u32, u32, u32);
void Battle_StartThreePointCameraMove(u32 destinationViewX, u32 destinationViewY, u32 stepCount)
{
    Battle_GetContext()[0xc936] = 1;
    CameraCurve_InitThreePointMove(Battle_GetContext() + 0xc594, destinationViewX, destinationViewY, stepCount);
}
