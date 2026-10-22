#include "types.h"

extern s32 func_ov007_02136124(void *a);
extern void func_ov007_02136140(void *a);

void *func_ov007_02136154(void *a)
{
    if (a == 0) {
        return 0;
    }
    if (func_ov007_02136124(a) == 0) {
        return a;
    }
    func_ov007_02136140(a);
    return 0;
}
