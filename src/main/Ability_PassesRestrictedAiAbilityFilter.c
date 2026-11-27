#include "types.h"
typedef struct { u8 p0[0x20]; u32 pad:5; u32 f:1; } S;
extern S *AbilityData_GetRecord(void);
BOOL Ability_PassesRestrictedAiAbilityFilter(void) {
    return AbilityData_GetRecord()->f != 0;
}
