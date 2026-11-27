#include "types.h"

typedef struct { u32 p0 : 14; s32 f14 : 1; } F;

extern F *SaveData_GetSecondaryBlockThunk(void);

u8 UnitList_GetSavedSceneFilterMask(void)
{
    return SaveData_GetSecondaryBlockThunk()->f14 ? 7 : 3;
}
