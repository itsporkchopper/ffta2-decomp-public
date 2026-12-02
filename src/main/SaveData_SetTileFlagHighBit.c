#include "types.h"
extern void SaveData_OrTileFlags(u32 orMask, u32 x, u32 y);
void SaveData_SetTileFlagHighBit(u32 x, u32 y) {
    SaveData_OrTileFlags(128, x, y);
}
