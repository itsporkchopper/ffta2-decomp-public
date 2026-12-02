#include "types.h"
extern void UnitSelection_WaitUntilIdle(void *self);
extern void Battle_RequestFirstCachedOrderUnitPreview(void);
void Battle_RequestFirstCachedOrderUnitPreviewAndWait(void *self)
{
    UnitSelection_WaitUntilIdle(self);
    Battle_RequestFirstCachedOrderUnitPreview();
    UnitSelection_WaitUntilIdle(self);
}
