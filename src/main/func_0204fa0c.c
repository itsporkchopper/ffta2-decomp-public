#include "types.h"
extern void Obj_ClearCurrent(void *);
extern void func_0204fd9c(void *);
void func_0204fa0c(void *o)
{
    Obj_ClearCurrent(o);
    func_0204fd9c(o);
}
