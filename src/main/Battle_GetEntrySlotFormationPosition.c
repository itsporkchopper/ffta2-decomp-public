#include "types.h"
void Battle_GetEntrySlotFormationPosition(s32 k, u8 *a, u8 *b) {
    switch (k) {
    case 0: *a = 1; *b = 2; break;
    case 1: *a = 1; *b = 1; break;
    case 2: *a = 0; *b = 1; break;
    case 3: *a = 2; *b = 1; break;
    case 4: *a = 0; *b = 0; break;
    default: *a = 2; *b = 0; break;
    }
}
