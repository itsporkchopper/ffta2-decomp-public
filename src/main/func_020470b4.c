#include "types.h"
typedef struct { u8 p0[0xb]; u8 b; } S;
extern S *AbilityData_GetRecord(void);
BOOL func_020470b4(void) { return AbilityData_GetRecord()->b == 0x12; }
