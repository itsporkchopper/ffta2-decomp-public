#include "types.h"
extern u8 *gWorldMap;
extern void UiObj_SetVisible(u32 a, u32 b);
void func_ov003_0213366c(u32 a)
{
    UiObj_SetVisible(*(u32 *)(gWorldMap + 0x168), a);
}
