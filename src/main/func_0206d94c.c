#include "types.h"
typedef struct { u32 pad; u8 b4; } G;
extern G data_02129a74;
#pragma opt_propagation off
void func_0206d94c(u32 a)
{
    u32 v = 1; data_02129a74.b4 = v; if (a != 0) { data_02129a74.b4 = (v & 0xff) | 2; }
}
