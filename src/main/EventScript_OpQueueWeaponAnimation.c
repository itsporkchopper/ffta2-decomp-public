#include "event_script_opcode.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern s32 Unit_ResolveSelector(u32 a);
extern s32 Unit_GetProperty(s32 o, s32 m);
extern void UnitActor_QueueWeaponTileAnimationByUnit(s32 o, u32 b, u32 c);
extern void UnitActor_QueueAnimationWaitByUnit(s32 o);
extern s32 Unit_GetDirection(s32 o);
extern void UnitActor_QueueWeaponAnimationInDirectionByUnit(s32 o, s32 b);
extern void UnitActor_HasFirstLayerEvent9ByUnit(void);
static inline BOOL z(s32 o) { return Unit_GetProperty(o, 6) == 0; }
s32 EventScript_OpQueueWeaponAnimation(EventScriptContext *opcodeContext, u8 *command) {
    S *scriptView = (S *)opcodeContext;
    s32 o = Unit_ResolveSelector(command[2]);
    u32 m = command[3];
    if (z(o)) return 0x10;
    if ((m & 1) == 0) {
        UnitActor_QueueWeaponTileAnimationByUnit(o, command[4], command[5]);
        UnitActor_QueueAnimationWaitByUnit(o);
    } else {
        u32 r = command[4];
        if (r == 0x1f) r = Unit_GetDirection(o);
        UnitActor_QueueWeaponAnimationInDirectionByUnit(o, r);
        UnitActor_QueueAnimationWaitByUnit(o);
    }
    scriptView->f8 = o;
    if (m >= 2) { scriptView->f1c = UnitActor_HasFirstLayerEvent9ByUnit; return 0x17; }
    return 0x1c;
}
