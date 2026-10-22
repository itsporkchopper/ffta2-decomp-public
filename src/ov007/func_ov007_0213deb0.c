#include "types.h"
extern s32 func_ov007_0213de80(void *o);
extern void func_ov007_0213de9c(void *o);
void *func_ov007_0213deb0(void *o)
{
    if (o == 0) return 0;
    if (func_ov007_0213de80(o) == 0) return o;
    func_ov007_0213de9c(o);
    return 0;
}
