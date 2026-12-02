#include "types.h"
extern void Unit_GetProperty(void *unit, s32 propertyId);
extern void MI_CpuCopy8(void *a, void *b, s32 c);
void Unit_SelfCopyTwelveByteBuffer(void *selfCopyBuffer, void *b)
{
    Unit_GetProperty(b, 0x27);
    MI_CpuCopy8(selfCopyBuffer, selfCopyBuffer, 0xc);
}
