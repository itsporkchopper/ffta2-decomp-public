#include "types.h"
typedef struct { u32 f0, f4, f8, fc; } E;
u32 BattleMapObject_GetTileData(E *e) { return e->fc; }
