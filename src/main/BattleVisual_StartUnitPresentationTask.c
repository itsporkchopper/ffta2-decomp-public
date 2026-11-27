#include "types.h"
typedef struct { u8 pad[8]; u32 f8; } Tk;
typedef struct { Tk *f0, *f4, *f8; } G;
extern G gBattleVisualUnitPresentationTask;
extern Tk *Task_Create(u32, void *, u32, u32);
extern void BattleVisual_RunUnitPresentationTask(void);
void BattleVisual_StartUnitPresentationTask(u32 a, u32 b)
{
    gBattleVisualUnitPresentationTask.f0 = Task_Create(5, BattleVisual_RunUnitPresentationTask, 0x2000, 0xa9);
    gBattleVisualUnitPresentationTask.f0->f8 = (a != 0 ? 1 : 0) | (b != 0 ? 2 : 0);
}
