#include "types.h"
typedef struct { u8 p[8]; s32 f8; u8 q[0x264]; u32 f270_0 : 1; u32 f270_1 : 1; u32 f270_2 : 1; u32 f270_3 : 1; u32 f270_4 : 1; u32 f270_5 : 1; } O;
extern void func_02053924(s32);
void func_0204e480(O *o)
{
    if (o == 0) return;
    if (o->f270_4 != 1) return;
    func_02053924(o->f8);
}
