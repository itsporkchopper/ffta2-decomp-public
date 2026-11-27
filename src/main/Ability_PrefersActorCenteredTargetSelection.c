#include "types.h"
typedef struct { u8 p0[0xb]; u8 b; } S;
extern S *AbilityData_GetRecord(void);
BOOL Ability_PrefersActorCenteredTargetSelection(void) {
    switch (AbilityData_GetRecord()->b) {
    case 4: case 5: case 8: case 11:
        return 1;
    default:
        return 0;
    }
}
