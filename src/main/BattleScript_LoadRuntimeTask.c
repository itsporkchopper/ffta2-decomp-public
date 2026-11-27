#include "types.h"
typedef struct { u32 f0; s32 f4; u32 f8; } O;
typedef struct { u8 pad[8]; O *f8; } Task;
typedef struct { u8 pad[0x2d0]; O *f2d0; } R;
extern u32 Mem_AllocHeap5(u32);
extern u32 BattleScript_LoadLowScriptBlocking(s32, void *, Task *);
extern R *BattleScript_CreateVmContextWithAllocator(u32, void *);
void BattleScript_LoadRuntimeTask(Task *self)
{
    O *o = self->f8;
    u32 r = BattleScript_LoadLowScriptBlocking((s16)o->f4, Mem_AllocHeap5, self);
    if (r != 0) {
        R *n = BattleScript_CreateVmContextWithAllocator(r, Mem_AllocHeap5);
        o->f0 = (u32)n;
        n->f2d0 = o;
    }
    o->f8 = 0;
}
