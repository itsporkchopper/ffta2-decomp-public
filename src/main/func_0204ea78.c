#include "types.h"
typedef struct { u8 p[0x270]; u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; } O;
void func_0204ea78(O *o, u32 v)
{
    o->b3 = v;
}
