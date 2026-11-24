#include "types.h"
extern void UiDsl_RequestLoad(u32 a, u32 b, u32 c);
void UiLayout_Load(u32 a, u32 b)
{
    UiDsl_RequestLoad(0, a, b);
}
