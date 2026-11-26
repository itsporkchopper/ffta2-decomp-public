#include "types.h"
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
typedef struct { u8 pad[0xc000 + 0x90c]; T *f90c; } S;
typedef struct { u8 pad[0x32]; u16 f32; u8 f34; u8 pad2[3]; void *f38; } A;
#pragma opt_propagation off
static inline BOOL lt(A *a) { return a->f32 < 0xff; }
extern void UnitActor_QueueAnimationWaitByUnit(void *);
extern void UnitActor_QueueAnimationByUnit(void *, s32, s32, s32, s32);
extern s32 Battle_GetContext(void);
extern s32 UnitActor_AreAllQueuesEmpty(s32);
void BattleVisual_QueueAnimationAndWaitForQueues(S *s, A *a)
{
    s32 r;
    if (lt(a)) {
        UnitActor_QueueAnimationWaitByUnit(a->f38);
        UnitActor_QueueAnimationByUnit(a->f38, a->f32, a->f34, 2, 1);
    }
    do {
        s->f90c->f0c(1);
        if (Battle_GetContext() == 0) {
            r = 1;
        } else {
            r = UnitActor_AreAllQueuesEmpty(Battle_GetContext() + 0x9db8);
        }
    } while (r == 0);
}
#pragma opt_propagation reset
