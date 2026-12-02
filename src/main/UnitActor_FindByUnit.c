#include "types.h"
extern u32 List_FindByKey(u32 node, u32 key);
u32 UnitActor_FindByUnit(u8 *actorManager, u32 unit) { return List_FindByKey(*(u32 *)(actorManager + 0x25a0), unit); }
