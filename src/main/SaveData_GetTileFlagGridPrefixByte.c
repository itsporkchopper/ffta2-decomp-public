#include "save_data.h"
extern SaveTileFlagGrid *SaveData_GetTileFlagGridState(void);
u32 SaveData_GetTileFlagGridPrefixByte(u32 prefixIndex) {
    SaveTileFlagGrid *tileFlagGridState = SaveData_GetTileFlagGridState();
    return tileFlagGridState->prefixBytes[prefixIndex & 7];
}
