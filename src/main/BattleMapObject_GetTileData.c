#include "save_data.h"
typedef struct { u32 f0, f4, f8; SaveMapObjectTileData *tileData; } E;
SaveMapObjectTileData *BattleMapObject_GetTileData(E *mapObjectEntry) { return mapObjectEntry->tileData; }
