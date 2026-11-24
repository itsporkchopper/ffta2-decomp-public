#include "types.h"
extern void Obj_DestroyById(void *);
void func_020af508(s32 *p)
{
    if (p == 0 || *p == -1) {
        return;
    }
    Obj_DestroyById(p);
}
