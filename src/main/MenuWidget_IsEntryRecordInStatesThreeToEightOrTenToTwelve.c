#include "types.h"
typedef struct { u8 lo : 4; u8 f : 3; } F;
s32 MenuWidget_IsEntryRecordInStatesThreeToEightOrTenToTwelve(F *p)
{
    switch (p->lo) {
    case 3: case 4: case 5: case 6: case 7: case 8:
    case 10: case 11: case 12:
        return 1;
    default:
        return 0;
    }
}
