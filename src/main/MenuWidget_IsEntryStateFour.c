#include "types.h"
typedef struct { u8 lo : 4; u8 f : 3; } F;
s32 MenuWidget_IsEntryStateFour(F *p)
{
    switch (p->lo) {
    default: return 0;
    case 4: return 1;
    }
}
