#include "types.h"
typedef struct { u8 p0[0x11]; struct { u8 v; u8 pad[3]; } e[4]; } S;
extern S *AbilityData_GetRecord(void);
BOOL Ability_HasEffectOperation2C(void) {
    S *s = AbilityData_GetRecord();
    if (s->e[0].v == 0x2c) return 1;
    if (s->e[1].v == 0x2c) return 1;
    if (s->e[2].v == 0x2c) return 1;
    return s->e[3].v == 0x2c;
}
