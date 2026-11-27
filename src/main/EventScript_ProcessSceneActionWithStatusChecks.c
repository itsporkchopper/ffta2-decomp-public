#include "types.h"
typedef struct { u8 p0[0x11]; u8 f11; } Q;
extern s32 EventScript_ProcessSceneAction(s32);
extern s32 EventScript_ApplySceneUnitCountAndFlagChecks(s32);
extern Q *SaveData_GetSceneLoadParameters(void);
extern s32 EventScript_GetSceneCheckResult(void);
extern void EventScript_ClearQueueAndProcessSceneAction(void);
s32 EventScript_ProcessSceneActionWithStatusChecks(s32 a)
{
    s32 r;
    Q *q;
    r = 0;
    if (a != 0xe) r = EventScript_ProcessSceneAction(a);
    if (a <= 4) {
        if (a < 1) goto fail;
        if (a != 1 && a != 3 && a != 4) goto fail;
    } else if (a != 0xe) goto fail;
    r = EventScript_ApplySceneUnitCountAndFlagChecks(r);
    if (r != 0x10) goto fail;
    q = SaveData_GetSceneLoadParameters();
    if (EventScript_GetSceneCheckResult() == 2 && q->f11 != 0) {
        EventScript_ClearQueueAndProcessSceneAction();
        return 1;
    }
    return EventScript_ProcessSceneAction(5);
fail:
    return r;
}
