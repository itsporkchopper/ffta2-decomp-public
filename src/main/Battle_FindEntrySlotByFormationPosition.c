#include "types.h"
s32 Battle_FindEntrySlotByFormationPosition(s32 a, s32 b) {
    if (a == 1 && b == 2) return 0;
    if (a == 1 && b == 1) return 1;
    if (a == 0 && b == 1) return 2;
    if (a == 2 && b == 1) return 3;
    if (a == 0 && b == 0) return 4;
    if (a == 2 && b == 0) return 5;
    return -1;
}
