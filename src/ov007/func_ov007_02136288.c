#include "types.h"

extern s32 func_ov007_0213de80(void *a);
extern void UiObj_Destroy(void *a);

void *func_ov007_02136288(void *a)
{
    if (a == 0) {
        return 0;
    }
    if (func_ov007_0213de80(a) == 0) {
        return a;
    }
    UiObj_Destroy(a);
    return 0;
}
