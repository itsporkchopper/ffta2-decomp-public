#include "types.h"
typedef struct { u8 p0[0xb]; u8 b; } S;
extern S *AbilityData_GetRecord(void);
BOOL Ability_UsesTargetModeFour(void) {
    switch (AbilityData_GetRecord()->b) {
    case 4:
        return 1;
    default:
        return 0;
    }
}
