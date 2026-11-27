#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern void UnitActor_SetTextureUploadOnReuseSuppressed(u8 *a, s32 b);

void UnitActor_SyncTextureUploadSuppressionToPaletteModeByUnit(s32 a)
{
    u8 *h = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (h == 0) return;
    if (*(u16 *)(h + 0xd8) == 1) {
        UnitActor_SetTextureUploadOnReuseSuppressed(h, 1);
    } else {
        UnitActor_SetTextureUploadOnReuseSuppressed(h, 0);
    }
}
