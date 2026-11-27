#include "types.h"
typedef struct { u8 pad[0xc918]; s32 f918; } G;
extern G *Battle_GetContext(void);
extern void Battle_SetUnitReadinessAboveOrderLeader(s32);
void Battle_SetCurrentUnitReadinessAboveOrderLeader(s32 a)
{
    if (Battle_GetContext() != 0) Battle_GetContext()->f918 = 0;
    Battle_SetUnitReadinessAboveOrderLeader(a);
    if (Battle_GetContext() == 0) return;
    Battle_GetContext()->f918 = a;
}
