#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlock(void);
SaveMapObjectTileData *BattleMapObject_GetTileDataRecordPool(void) {
    return SaveData_GetSecondaryBlock()->mapObjectTileData;
}
