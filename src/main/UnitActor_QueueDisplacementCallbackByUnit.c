#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern void UnitActor_QueueDisplacement(u8 *a, u8 *b, s32 c, s32 d, s32 e, s32 f, s32 g);

void UnitActor_QueueDisplacementCallbackByUnit(s32 unit, s32 targetTileX, s32 targetTileY, s32 callbackAddress, s32 callbackContextAddress)
{
    u8 *actor = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unit);
    if (actor == 0) return;
    UnitActor_QueueDisplacement(Battle_GetContext() + 0x1b8 + 0x9c00, actor, targetTileX, targetTileY, 0, callbackAddress, callbackContextAddress);
}
