#include "types.h"
extern struct { u32 pad[3]; u32 n; } gBattleControl;
extern u32 Task_Create(s32 a, void *b, s32 c, s32 d);
extern void Battle_LoadActorAuxiliaryGraphicsTask(void);
void Battle_StartActorAuxiliaryGraphicsLoad(void)
{
    gBattleControl.n = 0;
    Task_Create(5, Battle_LoadActorAuxiliaryGraphicsTask, 0x2000, 0xa9);
}
