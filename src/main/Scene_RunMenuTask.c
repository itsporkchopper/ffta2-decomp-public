#include "scene_runtime_tasks.h"
#include "save_data.h"


extern s32 Obj_RunSceneMenuChoiceList(void *, s32);
extern void Scene_RunBattleStartTextSequenceAndWait(void *);
extern s32 SaveMenu_RunSceneSaveSequence(void *);
extern SaveSceneLoadParameters *SaveData_GetSceneLoadParameters(void);
extern s32 Scene_RunQueuedActionConfirmation(void *);
extern s32 Scene_RunActionFourteenConfirmation(void *);
extern void System_RunOptionsMenu(void *);
extern void Scene_RunPartyMenuAndWait(void *);

void Scene_RunMenuTask(void *task)
{
    SceneRuntimeTaskControl *runtimeTaskTable;
    s32 keepRunning;
    s32 selectedChoice;
    s32 z1, z2, z3;
    runtimeTaskTable = Scene_GetRuntimeTaskTable();
    z1 = z2 = z3 = selectedChoice = 0;
    keepRunning = 1;
    goto cond;
body:
    selectedChoice = Obj_RunSceneMenuChoiceList(task, selectedChoice);
    switch (selectedChoice) {
    case -1:
        keepRunning = z3;
        break;
    case 0:
        Scene_RunBattleStartTextSequenceAndWait(task);
        break;
    case 1:
        if (SaveMenu_RunSceneSaveSequence(task) == 0) keepRunning = z2;
        break;
    case 2:
        if (SaveData_GetSceneLoadParameters()->queuedActionMode != 0) {
            if (Scene_RunQueuedActionConfirmation(task) == 0) keepRunning = z1;
        } else {
            if (Scene_RunActionFourteenConfirmation(task) == 0) keepRunning = 0;
        }
        break;
    case 3:
        System_RunOptionsMenu(task);
        break;
    case 4:
        Scene_RunPartyMenuAndWait(task);
        break;
    }
cond:
    if (keepRunning != 0) goto body;
    runtimeTaskTable->taskHandles[SCENE_TASK_MENU_OR_SAVE_WRITE] = 0;
}
