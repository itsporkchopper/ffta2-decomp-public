#include "save_data.h"
extern SaveTileFlagGrid *SaveData_GetTileFlagGridState(void);
void SaveData_SetTileFlagGridPrefixByte(u32 prefixIndex, u8 prefixMessageOffset) {
    SaveTileFlagGrid *tileFlagGridState = SaveData_GetTileFlagGridState();
    tileFlagGridState->prefixBytes[prefixIndex & 7] = prefixMessageOffset;
}
