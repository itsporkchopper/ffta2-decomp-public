#include "types.h"

extern void Obj_ClearCurrent(void *o);
extern void func_020505e4(void *o);

void func_0205005c(void *o)
{
    Obj_ClearCurrent(o);
    func_020505e4(o);
}
