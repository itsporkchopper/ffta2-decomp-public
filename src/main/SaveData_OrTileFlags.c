#include "save_data.h"
extern SaveTileFlagGrid *SaveData_GetTileFlagGridState(void);
void SaveData_OrTileFlags(u8 orMask, u32 x, u32 y) {
    SaveTileFlagGrid *tileFlagGridState = SaveData_GetTileFlagGridState();
    if (x < 0x10 && y < 0x10) {
        u8 *tileFlagBytes = tileFlagGridState->tileFlags[0];
        tileFlagBytes[x + y * 16] |= orMask;
    }
}
