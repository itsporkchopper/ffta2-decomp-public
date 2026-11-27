#include "types.h"

typedef struct { u8 pad[0x11]; u8 f11; } Q;
typedef struct { u8 pad[0x48]; s32 f48; } R;
extern R *Scene_GetRuntimeTaskTable(void *);
extern s32 Obj_RunSceneMenuChoiceList(void *, s32);
extern void Scene_RunBattleStartTextSequenceAndWait(void *);
extern s32 SaveMenu_RunSceneSaveSequence(void *);
extern Q *SaveData_GetSceneLoadParameters(void);
extern s32 Scene_RunQueuedActionConfirmation(void *);
extern s32 Scene_RunActionFourteenConfirmation(void *);
extern void System_RunOptionsMenu(void *);
extern void Scene_RunPartyMenuAndWait(void *);

void Scene_RunMenuTask(void *a)
{
    R *r;
    s32 go;
    s32 v;
    s32 z1, z2, z3;
    r = Scene_GetRuntimeTaskTable(a);
    z1 = z2 = z3 = v = 0;
    go = 1;
    goto cond;
body:
    v = Obj_RunSceneMenuChoiceList(a, v);
    switch (v) {
    case -1:
        go = z3;
        break;
    case 0:
        Scene_RunBattleStartTextSequenceAndWait(a);
        break;
    case 1:
        if (SaveMenu_RunSceneSaveSequence(a) == 0) go = z2;
        break;
    case 2:
        if (SaveData_GetSceneLoadParameters()->f11 != 0) {
            if (Scene_RunQueuedActionConfirmation(a) == 0) go = z1;
        } else {
            if (Scene_RunActionFourteenConfirmation(a) == 0) go = 0;
        }
        break;
    case 3:
        System_RunOptionsMenu(a);
        break;
    case 4:
        Scene_RunPartyMenuAndWait(a);
        break;
    }
cond:
    if (go != 0) goto body;
    r->f48 = 0;
}
