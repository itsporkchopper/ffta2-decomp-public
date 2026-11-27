#include "types.h"
typedef struct { u8 p[0x1a0]; s32 f1a0; s32 f1a4; u8 q[0xc8]; u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; } O;
extern void Sound_PlayMenuEffect(int);
void Obj_RequestOpen(O *o)
{
    o->f1a0 = 1;
    o->f1a4 = 1;
    if (o->b5 == 0) Sound_PlayMenuEffect(12);
}
