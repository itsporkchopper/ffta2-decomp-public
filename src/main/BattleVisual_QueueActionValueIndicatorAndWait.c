#include "types.h"
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
typedef struct { u8 pad[0xc000 + 0x90c]; T *f90c; } S;
typedef struct { u8 pad[0x38]; void *f38; } A;
typedef struct { u8 pad[0x6e]; s16 f6e; } B;
extern B *Battle_GetPrimaryActionUnitList(A *);
extern void BattleVisual_QueueUnitValueIndicator(void *, s32, s32, s32);
extern s32 BattleVisual_IsActiveDisplayListEmptyOrAbsent(void);
void BattleVisual_QueueActionValueIndicatorAndWait(S *s, A *a)
{
    B *b = Battle_GetPrimaryActionUnitList(a);
    if (b == 0) return;
    BattleVisual_QueueUnitValueIndicator(a->f38, b->f6e, 0, 1);
    for (;;) {
        if (BattleVisual_IsActiveDisplayListEmptyOrAbsent() != 0) return;
        s->f90c->f0c(1);
    }
}
