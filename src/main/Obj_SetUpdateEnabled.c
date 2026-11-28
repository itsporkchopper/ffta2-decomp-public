#include "types.h"
typedef struct { u8 p[0x270]; u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; } O;
void Obj_SetUpdateEnabled(O *o, u32 updateEnabled)
{
    o->b1 = updateEnabled;
}
