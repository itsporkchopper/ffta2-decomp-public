#include "types.h"

typedef struct { u32 a; u32 backTexture; u32 initialTexture; u32 d; } StaffRollContextAccess;
extern StaffRollContextAccess gStaffRoll;
extern u8 gStaffRollBackTextureName[], gStaffRollInitialTextureName[];
extern u32 UiTexture_GetOrLoad(s32 a, void *b, s32 c, s32 d);

void StaffRoll_LoadResources(void)
{
    gStaffRoll.backTexture = UiTexture_GetOrLoad(0, gStaffRollBackTextureName, 1, 0);
    gStaffRoll.initialTexture = UiTexture_GetOrLoad(0, gStaffRollInitialTextureName, 1, 0);
}
