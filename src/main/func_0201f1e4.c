#include "types.h"

extern void Graphics_UpdateFadesAndPaletteTransformsThunk(void);
extern void SaveData_UpdatePlayTime(void);

void func_0201f1e4(void)
{
    Graphics_UpdateFadesAndPaletteTransformsThunk();
    SaveData_UpdatePlayTime();
}
