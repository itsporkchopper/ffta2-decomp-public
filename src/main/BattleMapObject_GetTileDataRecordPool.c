#include "types.h"
extern u8 *SaveData_GetSecondaryBlock(void);
u8 *BattleMapObject_GetTileDataRecordPool(void) {
    return SaveData_GetSecondaryBlock() + 0x12dc;
}
