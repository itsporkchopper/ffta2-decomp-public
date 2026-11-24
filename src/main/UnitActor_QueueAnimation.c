#include "types.h"
extern void *UnitActor_PrependCommand(void *a, void *n);
extern void *UnitActor_EnqueueCommand(void *a, void *n);
extern void func_02059af4(void *a, void *fn, void *n, u32 c, u32 d);
extern void UnitActor_QueueAnimationCommand(void *a, void *fn, void *n, u32 c, u32 d, u32 e);
typedef struct { u8 p[0x2000]; u8 q[0x5a8]; void *f5a8; } A;

void UnitActor_QueueAnimation(A *a, void *n, u32 c, u32 d, u32 e, u32 f, u32 g)
{
    switch (c < 0xff) { case 0: return; }
    if (g != 0) {
        if (f == 0 && a->f5a8 != n) goto skip;
        func_02059af4(a, UnitActor_PrependCommand, n, c, d);
skip:
        UnitActor_QueueAnimationCommand(a, UnitActor_PrependCommand, n, c, d, e);
        return;
    }
    UnitActor_QueueAnimationCommand(a, UnitActor_EnqueueCommand, n, c, d, e);
    if (f == 0 && a->f5a8 != n) return;
    func_02059af4(a, UnitActor_EnqueueCommand, n, c, d);
}
