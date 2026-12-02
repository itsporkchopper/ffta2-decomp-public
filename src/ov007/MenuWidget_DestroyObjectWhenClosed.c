#include "types.h"

extern s32 MenuWidget_GetObjectCloseFlag(void *object);
extern void MenuWidget_DestroyObjectIfPresent(void *object);

void *MenuWidget_DestroyObjectWhenClosed(void *object)
{
    if (object == 0) {
        return 0;
    }
    if (MenuWidget_GetObjectCloseFlag(object) == 0) {
        return object;
    }
    MenuWidget_DestroyObjectIfPresent(object);
    return 0;
}
