#include "save_data.h"
extern SaveTileFlagGrid *SaveData_GetTileFlagGridState(void);
u32 SaveData_GetTileFlagsAtPosition(u32 x, u32 y) {
    SaveTileFlagGrid *tileFlagGridState = SaveData_GetTileFlagGridState();
    if (x >= 0x10) return 0;
    if (y >= 0x10) return 0;
    return *(tileFlagGridState->tileFlags[0] + (x + y * 16));
}
