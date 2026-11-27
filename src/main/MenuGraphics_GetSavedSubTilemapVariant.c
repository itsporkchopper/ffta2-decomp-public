#include "types.h"

extern s32 SaveData_GetByteVariable(s32);

s32 MenuGraphics_GetSavedSubTilemapVariant(void)
{
    return SaveData_GetByteVariable(2);
}
