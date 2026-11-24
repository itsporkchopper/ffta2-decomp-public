#include "types.h"

extern s32 MenuWidget_IsClosed(void *a);
extern void UiObj_Destroy(void *a);

void *func_ov007_02136288(void *a)
{
    if (a == 0) {
        return 0;
    }
    if (MenuWidget_IsClosed(a) == 0) {
        return a;
    }
    UiObj_Destroy(a);
    return 0;
}
