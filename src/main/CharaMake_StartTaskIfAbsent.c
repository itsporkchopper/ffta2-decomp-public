#include "types.h"

extern s32 Scene_GetMenuTaskHandle(void);
extern void CharaMake_RunTask();
extern u8 *Task_Create(s32, void *, s32, s32);
extern void Scene_SetMenuTaskHandle(void);

void CharaMake_StartTaskIfAbsent(void)
{
    u8 *o;
    if (Scene_GetMenuTaskHandle() != 0) return;
    o = Task_Create(5, CharaMake_RunTask, 0, 0xb0);
    *(s32 *)(o + 8) = 0;
    Scene_SetMenuTaskHandle();
}
