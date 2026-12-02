#include "types.h"
typedef struct { u8 p[0x1e0]; void *f1e0; } O;
extern s32 List_FindByKey(void *node, u32 key);
s32 BattleMapObject_FindEntryByKey(O *o, u32 key) { return List_FindByKey(o->f1e0, key); }
