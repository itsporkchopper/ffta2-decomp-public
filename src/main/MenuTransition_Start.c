#include "types.h"
typedef struct { u32 f0, f4, transitionActive, fc; } MenuTransitionControlPrefixView;
typedef struct { u32 pad[2]; u32 transitionMode; } MenuTransitionModeTaskPrefixView;
extern MenuTransitionControlPrefixView gMenuGraphicsControl;
extern MenuTransitionModeTaskPrefixView *Task_Create(s32 heapId, void *entryPoint, u32 stackSize, u32 taskId);
extern void MenuTransition_RunTask(void *task);
s32 MenuTransition_Start(u32 transitionMode, MenuTransitionModeTaskPrefixView *task)
{
    if (gMenuGraphicsControl.transitionActive != 0) {
        return 0;
    }
    gMenuGraphicsControl.transitionActive = 1;
    if (task == 0) {
        MenuTransitionModeTaskPrefixView *createdTask = Task_Create(3, MenuTransition_RunTask, 0x1000, 0xbc);
        createdTask->transitionMode = transitionMode;
    } else {
        task->transitionMode = transitionMode;
        MenuTransition_RunTask(task);
    }
    return 1;
}
