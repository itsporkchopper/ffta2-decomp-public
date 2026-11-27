#include "types.h"
typedef struct { u8 p0[0x10]; u8 e[16]; } S;
extern S *AbilityData_GetRecord(void);
BOOL Ability_HasSelfEffectOperation0EWithZeroArgument(void)
{
    S *s = AbilityData_GetRecord();
    s32 i = 0;
    u8 a, b, c;
    goto cond;
body:
    switch (i) {
    case 0: a = s->e[0]; b = s->e[1]; c = s->e[3]; break;
    case 1: a = s->e[4]; b = s->e[5]; c = s->e[7]; break;
    case 2: a = s->e[8]; b = s->e[9]; c = s->e[11]; break;
    case 3: a = s->e[12]; b = s->e[13]; c = s->e[15]; break;
    }
    if (a == 10 && c == 0 && b == 14) return 1;
    i++;
cond:
    if (i < 4) goto body;
    return 0;
}
