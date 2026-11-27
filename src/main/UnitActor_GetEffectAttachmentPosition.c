#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);
extern void UnitActor_GetEffectiveRenderPositionByUnit(u32, u32);
extern u32 UnitActor_IsBelowFlaggedTileSurface(u8 *);
void UnitActor_GetEffectAttachmentPosition(u32 a, s16 *b)
{
    UnitActor_GetEffectiveRenderPositionByUnit(a, (u32)b);
    if (UnitActor_IsBelowFlaggedTileSurface(UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, a)) != 0) {
        b[1] = b[1] - 8;
    }
}
