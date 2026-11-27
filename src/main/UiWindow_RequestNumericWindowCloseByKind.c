#include "types.h"
extern u8 *UiWindow_FindNumericWindowByKind();
extern void func_020e391c(u8 *o);
void UiWindow_RequestNumericWindowCloseByKind(void)
{
    u8 *o = UiWindow_FindNumericWindowByKind();
    if (o == 0) {
        return;
    }
    func_020e391c(o);
}
