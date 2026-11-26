#include "types.h"

extern s32 MenuWidget_GetObjectCloseFlag(void *a);
extern void MenuWidget_DestroyObjectIfPresent(void *a);

void *MenuWidget_DestroyObjectWhenClosed(void *a)
{
    if (a == 0) {
        return 0;
    }
    if (MenuWidget_GetObjectCloseFlag(a) == 0) {
        return a;
    }
    MenuWidget_DestroyObjectIfPresent(a);
    return 0;
}
