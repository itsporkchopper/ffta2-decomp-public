#include "types.h"

extern void Task_Kill(void);
extern void Scene_SetMenuTaskHandle(s32);
extern void CharaMake_StateStep(void);

void CharaMake_RunTask(u8 *o)
{
    switch (*(s32 *)(o + 8)) {
    case 0:
        *(s32 *)(o + 8) = 3;
        break;
    case 1:
        *(s32 *)(o + 8) = 2;
        Task_Kill();
        Scene_SetMenuTaskHandle(0);
        break;
    default:
        CharaMake_StateStep();
        break;
    }
}
