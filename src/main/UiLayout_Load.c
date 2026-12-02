#include "types.h"
extern s32 UiDsl_RequestLoad(u32 context, u32 resourceName, u32 c);
s32 UiLayout_Load(u32 resourceName, u32 allocationMode)
{
    return UiDsl_RequestLoad(0, resourceName, allocationMode);
}
