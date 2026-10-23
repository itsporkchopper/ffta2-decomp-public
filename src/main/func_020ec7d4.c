#include "types.h"
typedef struct { u32 f0, f4, f8; } G;
extern G data_02131b50;
extern void func_020ec408(void *);
void func_020ec7d4(void *self)
{
    func_020ec408(self);
    data_02131b50.f0 = 0;
}
