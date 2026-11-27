#include "types.h"
typedef struct { u8 p[0x1e0]; void *f1e0; } O;
void *BattleMapObject_GetEntryListHead(O *o) { return o->f1e0; }
