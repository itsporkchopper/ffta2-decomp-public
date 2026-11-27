#include "types.h"
extern u32 func_02113b0c(u32 a, s32 b);
s32 EventScript_HasRecordedUnitAssociation(u32 a)
{
    return func_02113b0c(a & 0xff, 0) != 0;
}
