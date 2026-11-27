#include "types.h"
typedef struct { u8 p0[0x20]; u32 pad:7; u32 f:1; } S;
extern S *AbilityData_GetRecord(void);
BOOL Ability_IsReflectable(void) {
    return AbilityData_GetRecord()->f != 0;
}
