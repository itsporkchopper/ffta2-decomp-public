#include "types.h"
extern u32 List_FindByKey(u32 a);
u32 UnitActor_FindByUnit(u8 *o) { return List_FindByKey(*(u32 *)(o + 0x25a0)); }
