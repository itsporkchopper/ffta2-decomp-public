#include "types.h"
extern void func_02092190(s16 *, void *);
extern void Map_ProjectWorldPositionVector(s16 *, s16 *);
void func_0209220c(s16 *o, void *p)
{
    s16 b[3];
    func_02092190(b, p);
    Map_ProjectWorldPositionVector(o, b);
}
