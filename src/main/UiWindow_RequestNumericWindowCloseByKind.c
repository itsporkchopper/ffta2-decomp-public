#include "types.h"
extern u8 *UiWindow_FindNumericWindowByKind();
extern void UiWindow_RequestNumericWindowClose(u8 *o);
void UiWindow_RequestNumericWindowCloseByKind(void)
{
    u8 *o = UiWindow_FindNumericWindowByKind();
    if (o == 0) {
        return;
    }
    UiWindow_RequestNumericWindowClose(o);
}
