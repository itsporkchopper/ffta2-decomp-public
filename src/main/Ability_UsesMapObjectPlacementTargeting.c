#include "types.h"
typedef struct { u8 p0[0x10]; u8 a; u8 b; } S;
extern S *AbilityData_GetRecord(void);
BOOL Ability_UsesMapObjectPlacementTargeting(void) {
    S *s = AbilityData_GetRecord();
    if (s->a == 8 && s->b == 0x96) return 1;
    return 0;
}
