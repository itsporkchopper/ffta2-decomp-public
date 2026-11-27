#include "types.h"
typedef struct { void *f0; } O;
void *BattleMapObject_GetNextEntry(O *o) { return o->f0; }
