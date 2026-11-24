#include "types.h"
extern u8 *Battle_GetContext(void);
extern u32 Unit_GetProperty(u32, u32);
extern void UnitActor_QueueStateAnimationByUnit();
static inline BOOL z6(u32 a) { return Unit_GetProperty(a, 6) == 0; }
u32 EventScript_QueueUnitStateAnimation(u32 a, u32 b)
{
    if (!z6(a)) UnitActor_QueueStateAnimationByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a, b);
    return a;
}
