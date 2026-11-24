#include "types.h"

typedef struct { u8 pad[0x144]; u32 f144; } I;
typedef struct { u8 pad[0x10]; I *p10; } N;
typedef struct O { u8 pad[0x74]; N *f74; } O;
typedef struct { u8 pad[0x2000]; u8 pad2[0x5a8]; O *f5a8; u8 pad3[4]; N **f5b0; } W;

extern void func_02059378(W *, O *, u32);
extern void func_020593ec(O *, u32);

void UnitActorManager_SetDoubleAnimationStepEnabled(W *w, O *o, u32 v)
{
    if (w->f5a8 == o) {
        func_02059378(w, o, v);
    } else {
        func_020593ec(o, v);
    }
}
