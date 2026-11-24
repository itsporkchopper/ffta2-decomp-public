#include "types.h"
extern struct { u32 pad[3]; u32 n; } gBattleControl;
extern u32 Task_Create(s32 a, void *b, s32 c, s32 d);
extern void func_0206f754(void);
void func_0206f724(void)
{
    gBattleControl.n = 0;
    Task_Create(5, func_0206f754, 0x2000, 0xa9);
}
