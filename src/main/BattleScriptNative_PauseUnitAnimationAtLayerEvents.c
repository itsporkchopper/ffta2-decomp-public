#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern const char gBattleScriptNativePauseUnitAnimationAtLayerEventsArgumentFormat[];
extern void *UnitActor_FindByUnit(void *, s32);
extern void UnitActor_QueueAnimationByUnit(s32, u32, u32, u32, u32);
extern s32 UnitActor_IsQueueEmptyByUnit(void *, s32);
extern s32 UnitActor_CollectAnimationLayerEvents(s16 *, void *, s32);
extern void UnitActor_SetAnimationLayerPaused(void *, s32, s32);
extern s32 UnitActor_IsAnimationFinished(void *);
extern void UnitActorManager_SetAnimationPaused(void *, void *, s32);
typedef struct { struct { u8 pad[0xc]; void (*f)(s32); } *vt; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 BattleScriptNative_PauseUnitAnimationAtLayerEvents(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s16 buf[8];
    s32 a, b, c, d, e;
    W *w;
    void *o;
    s32 i;
    s32 j;
    s32 n;
    w = vmView->f2d0;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativePauseUnitAnimationAtLayerEventsArgumentFormat, &a, &b, &c, &d, &e);
    o = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (b != 0xff) UnitActor_QueueAnimationByUnit(a, (u16)b, c & 0xff, 0, 0);
w0:
    w->vt->f(1);
    if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a) == 0) goto w0;
    goto test;
top:
    i = 0;
    goto icond;
ibody:
    if (e & (1 << i)) {
        n = UnitActor_CollectAnimationLayerEvents(buf, o, i);
        if (n != 0) {
            j = 0;
            goto jcond;
jbody:
            if ((s16)d == buf[j]) {
                e = e & ~(1 << i);
                UnitActor_SetAnimationLayerPaused(o, i, 1);
                goto inext;
            }
            j++;
jcond:
            if (j < n) goto jbody;
        }
    }
inext:
    i++;
icond:
    if (i < 4) goto ibody;
    if (e == 0) goto end;
    if (UnitActor_IsAnimationFinished(o) != 0) goto end;
    w->vt->f(1);
test:
    if (e != 0) goto top;
end:
    i = 0;
    j = 0;
    goto fcond;
fbody:
    UnitActor_SetAnimationLayerPaused(o, i, j);
    i++;
fcond:
    if (i < 4) goto fbody;
    UnitActorManager_SetAnimationPaused(Battle_GetContext() + 0x1b8 + 0x9c00, o, 1);
    return 2;
}
