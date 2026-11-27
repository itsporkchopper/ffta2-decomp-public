#include "types.h"

extern s32 Unit_ResolveSelector(u32);
extern s32 Unit_GetProperty(s32, s32);

s32 EventScript_QueryUnitTemplateId(u32 a)
{
    return Unit_GetProperty(Unit_ResolveSelector(a & 0xff), 4);
}
