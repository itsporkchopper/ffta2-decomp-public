#include "types.h"

extern void UiObj_Create(int, int, void *, int);
extern void MenuWidget_HandleHitRegionMessage(void);

void func_ov007_0213c2f0(void)
{
    UiObj_Create(0, 0x1c8, MenuWidget_HandleHitRegionMessage, 0);
}
