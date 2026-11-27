#include "types.h"
typedef struct { u8 p0[0x11]; u8 a; u8 p1[3]; u8 b; u8 p2[3]; u8 c; u8 p3[3]; u8 d; } S;
extern S *AbilityData_GetRecord(void);
BOOL Ability_HasBeyondUnitRelocationOperation(void)
{
    S *s = AbilityData_GetRecord();
    if (s->a == 0xa9) return 1;
    if (s->b == 0xa9) return 1;
    if (s->c == 0xa9) return 1;
    return s->d == 0xa9;
}
