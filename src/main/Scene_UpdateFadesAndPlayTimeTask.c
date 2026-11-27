#include "types.h"

extern void Graphics_UpdateFadesAndPaletteTransformsThunk(void);
extern void SaveData_UpdatePlayTime(void);

void Scene_UpdateFadesAndPlayTimeTask(void)
{
    Graphics_UpdateFadesAndPaletteTransformsThunk();
    SaveData_UpdatePlayTime();
}
