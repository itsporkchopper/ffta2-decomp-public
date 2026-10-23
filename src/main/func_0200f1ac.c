#include "types.h"
extern u32 data_02120a78;
void func_0200f1ac(void) { volatile u32 *p = (volatile u32 *)&data_02120a78; while (*p == 1) {} }
