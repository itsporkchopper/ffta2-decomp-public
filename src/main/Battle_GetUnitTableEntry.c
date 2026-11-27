#include "types.h"
extern u32 *Battle_GetUnitTable(void);
u32 Battle_GetUnitTableEntry(u32 i) { return Battle_GetUnitTable()[i]; }
