#include "types.h"

extern s32 func_ov007_02136124(void *a);
extern void MenuWidget_DestroyObjectIfPresent(void *a);

void *MenuWidget_DestroyObjectWhenClosed(void *a)
{
    if (a == 0) {
        return 0;
    }
    if (func_ov007_02136124(a) == 0) {
        return a;
    }
    MenuWidget_DestroyObjectIfPresent(a);
    return 0;
}
