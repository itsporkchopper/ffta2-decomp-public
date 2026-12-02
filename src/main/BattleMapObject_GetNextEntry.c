#include "types.h"
typedef struct { void *nextEntry; } O;
void *BattleMapObject_GetNextEntry(O *o) { return o->nextEntry; }
