#include "types.h"
extern u8 *gWorldMap;
extern void UiObj_SetVisible(u32 a, u32 b);
void func_ov003_02133740(u32 a)
{
    UiObj_SetVisible(*(u32 *)(gWorldMap + 0x164), a);
}
