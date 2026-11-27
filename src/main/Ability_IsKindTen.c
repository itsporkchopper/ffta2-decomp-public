#include "types.h"
typedef struct { u8 p0[0xf]; u8 b; } S;
extern S *AbilityData_GetRecord(void);
BOOL Ability_IsKindTen(void) {
    return AbilityData_GetRecord()->b == 10;
}
