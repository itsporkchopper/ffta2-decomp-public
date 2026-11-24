#include "types.h"

typedef struct { u32 a, b; } UnitDataGroupMaskView;

void AbilityGroup_CopyUnitMask(UnitDataGroupMaskView *src, UnitDataGroupMaskView *dst)
{
    dst->a = 0;
    dst->b = 0;
    dst->a = src->a;
    dst->b = src->b;
}
