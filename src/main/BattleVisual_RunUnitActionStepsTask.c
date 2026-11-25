#include "types.h"

typedef struct { u32 pad[10]; u32 f28_0 : 1; u32 f28_1 : 1; } A;
typedef struct { u8 pad[0x20]; u16 h20; } B;
typedef struct { B *a; u8 *b; s32 n; u32 f; } T;
typedef struct { u32 f0; u32 f4; T *t; void (*cb)(u32); } S;
extern void BattleVisual_PresentUnitActionStep(B *a, u32 b, u32 c, u32 d);
extern s32 func_02048b88(u32 a);

void BattleVisual_RunUnitActionStepsTask(S *s)
{
    s32 i = 0;
    T *t = s->t;
    u32 z = 0;
    goto cond;
    body:
    {
        s32 j = i + 1;
        u32 c;
        if (j >= t->n) c = z; else c = t->b[j];
        BattleVisual_PresentUnitActionStep(t->a, t->b[i], c, i);
        j = i + 1;
        if (j >= t->n) goto end;
        if (func_02048b88(t->a->h20) != 0 && ((A *)t->a)->f28_1) {
            s->cb(0x22);
        } else {
            s->cb(7);
        }
        i++;
    }
    cond:
    if (i < t->n) goto body;
    end:
    t->f = 0;
}
