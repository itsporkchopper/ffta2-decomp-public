#include "types.h"

typedef struct { u32 a; u32 b; u32 c; u32 d; } G;
extern G gStaffRoll;
extern u8 data_ov015_02133640[], data_ov015_0213364c[];
extern u32 UiTexture_GetOrLoad(s32 a, void *b, s32 c, s32 d);

void StaffRoll_LoadResources(void)
{
    gStaffRoll.b = UiTexture_GetOrLoad(0, data_ov015_02133640, 1, 0);
    gStaffRoll.c = UiTexture_GetOrLoad(0, data_ov015_0213364c, 1, 0);
}
