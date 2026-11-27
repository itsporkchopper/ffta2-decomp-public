#include "types.h"

typedef struct { u32 pad : 10; s32 f : 1; } Fl;
extern s32 Battle_CountUnitMatches(s32, s32, s32, s32);
extern Fl *SaveData_GetSecondaryBlockThunk(void);

BOOL Battle_HasUnitPlacementCapacity(s32 n)
{
    if (n < 0) {
        n = 12 - Battle_CountUnitMatches(4, 0, 0, 0);
        n -= Battle_CountUnitMatches(1, 0, 0, 0);
        if (n > 6) n = 6;
    }
    if (SaveData_GetSecondaryBlockThunk()->f) {
        n -= 3;
    }
    return n > Battle_CountUnitMatches(2, 1, 0, 0);
}
