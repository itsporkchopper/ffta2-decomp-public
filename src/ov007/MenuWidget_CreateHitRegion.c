#include "types.h"

extern void UiObj_Create(int, int, void *, int);
extern void MenuWidget_HandleHitRegionMessage(void);

void MenuWidget_CreateHitRegion(void)
{
    UiObj_Create(0, 0x1c8, MenuWidget_HandleHitRegionMessage, 0);
}
