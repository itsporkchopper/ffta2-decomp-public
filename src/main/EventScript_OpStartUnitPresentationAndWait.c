#include "types.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern void BattleVisual_StartUnitPresentationTask(u32 a, u32 b);
extern void BattleVisual_IsPresentationTaskIdle(void);
s32 EventScript_OpStartUnitPresentationAndWait(S *s, u8 *a) {
 u32 f;
 switch (a[2]) { default: f = 0; break; case 0: f = 1; }
 BattleVisual_StartUnitPresentationTask(1, f);
 s->f1c = BattleVisual_IsPresentationTaskIdle;
 return 0x2a;
}
