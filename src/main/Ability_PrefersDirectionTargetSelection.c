#include "types.h"
typedef struct { u8 p0[0xb]; u8 b; } S;
extern S *AbilityData_GetRecord(void);
BOOL Ability_PrefersDirectionTargetSelection(void) {
    switch (AbilityData_GetRecord()->b) {
    case 1: case 2: case 6: case 9: case 10: case 0x10: case 0x11:
        return 1;
    default:
        return 0;
    }
}
