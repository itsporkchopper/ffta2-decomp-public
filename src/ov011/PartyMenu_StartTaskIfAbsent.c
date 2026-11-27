#include "types.h"

extern s32 func_02089448(void);
extern void *Task_Create(s32, void *, s32, s32);
extern void Scene_SetMenuTaskHandle(void);
extern void PartyMenu_RunTask(void);

void PartyMenu_StartTaskIfAbsent(void) {
    u32 *p;
    if (func_02089448() != 0) return;
    p = Task_Create(0, PartyMenu_RunTask, 0, 0xb0);
    p[2] = 0;
    Scene_SetMenuTaskHandle();
}
