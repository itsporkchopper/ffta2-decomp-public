#include "types.h"
typedef struct { u8 p[0x1e0]; void *entryListHead; } O;
void *BattleMapObject_GetEntryListHead(O *o) { return o->entryListHead; }
