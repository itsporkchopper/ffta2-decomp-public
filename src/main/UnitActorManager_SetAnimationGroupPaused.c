#include "types.h"

typedef struct { u8 pad[0x144]; u32 f144; } I;
typedef struct { u8 pad[0x10]; I *p10; } N;
typedef struct O { u8 pad[0x74]; N *f74; } O;
typedef struct { u8 pad[0x2000]; u8 pad2[0x5a8]; O *f5a8; u8 pad3[4]; N **f5b0; } W;

extern void UnitActor_SetAnimationPaused(O *, u32);
extern void SpriteAnim_SetPaused(I *, u32);

void UnitActorManager_SetAnimationGroupPaused(W *w, u32 v)
{
    s32 i;
    if (w->f5a8 == 0) return;
    UnitActor_SetAnimationPaused(w->f5a8, v);
    i = 0;
    goto cond;
body:
    if (w->f5b0[i] != 0) {
        SpriteAnim_SetPaused(w->f5b0[i]->p10, v);
    }
    i++;
cond:
    if (i < 5) goto body;
}
