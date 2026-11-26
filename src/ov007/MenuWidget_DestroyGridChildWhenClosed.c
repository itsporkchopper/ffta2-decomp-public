#include "types.h"

extern BOOL MenuWidget_GetGridObjectCloseFlag(u32 a);
extern void UiObj_Destroy(u32 a);

u32 MenuWidget_DestroyGridChildWhenClosed(u32 a)
{
    if (a == 0) {
        return 0;
    }
    if (MenuWidget_GetGridObjectCloseFlag(a) == 0) {
        return a;
    }
    UiObj_Destroy(a);
    return 0;
}
