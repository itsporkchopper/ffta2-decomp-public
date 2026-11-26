#include "types.h"
extern u32 SaveData_GetFlag(u16 x);
u32 WorldMap_TestAreaRouteNodeFlag(u16 x) { return SaveData_GetFlag(x + 0x6a); }
