#include "types.h"
typedef struct { u16 a; u8 p[0x12]; u16 b; } S;
extern S *SystemData_GetAbilityVisualEntry(void);
BOOL Ability_PrefersTilePairTargetCamera(void)
{
    S *s = SystemData_GetAbilityVisualEntry();
    if (s->b == 0x11) return 1;
    return s->a == 0;
}
