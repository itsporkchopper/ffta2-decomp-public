#include "types.h"

typedef struct { u8 pad[0x144]; u32 f144; } I;
typedef struct { u8 pad[0x10]; I *p10; } N;
typedef struct O { u8 pad[0x74]; N *f74; } O;
typedef struct { u8 pad[0x2000]; u8 pad2[0x5a8]; O *f5a8; u8 pad3[4]; N **f5b0; } W;

extern void UnitActor_SetAnimationFrame(O *, u32);
extern void SpriteAnim_SetFrame(I *, u32);

#pragma opt_common_subs off
void UnitActorManager_SetGroupAnimationFrame(W *w, u32 v)
{
    u32 t;
    s32 i;
    if (w->f5a8 == 0) return;
    UnitActor_SetAnimationFrame(w->f5a8, (u16)v);
    t = v << 16;
    i = 0;
    t >>= 16;
    goto cond;
body:
    if (w->f5b0[i] != 0) {
        SpriteAnim_SetFrame(w->f5b0[i]->p10, t);
    }
    i++;
cond:
    if (i < 5) goto body;
}
