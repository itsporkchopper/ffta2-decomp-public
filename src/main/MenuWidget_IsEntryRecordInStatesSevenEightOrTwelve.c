#include "types.h"
typedef struct { u8 lo : 4; u8 f : 3; } F;
s32 MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(F *p)
{
    u32 v = p->lo;
    if (v != 7 && v != 8 && v != 12) return 0;
    return 1;
}
