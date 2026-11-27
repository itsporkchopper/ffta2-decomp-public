#include "types.h"
typedef struct { u8 lo : 4; u8 f : 3; } F;
s32 MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(F *p)
{
    switch (p->lo) {
    default: return 0;
    case 5: case 6: case 8: case 10: case 11: case 12: case 14:
        return 1;
    }
}
