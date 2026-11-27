#include "types.h"
extern void UnitSelection_WaitUntilIdle(void *a);
extern void Battle_RequestFirstCachedOrderUnitPreview(void);
void Battle_RequestFirstCachedOrderUnitPreviewAndWait(void *a)
{
    UnitSelection_WaitUntilIdle(a);
    Battle_RequestFirstCachedOrderUnitPreview();
    UnitSelection_WaitUntilIdle(a);
}
