#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
typedef struct { u8 pad[0xc]; void (*f0c)(s32 a); } V;
extern const char gScriptBuiltinSelectUnitDirectionArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern s32 Unit_UsesFixedSpriteFacing(s32 a);
extern s32 Battle_UsesAutomaticUnitCommandInput(s32 a);
extern void Task_WaitForInputOrTimeout(u32 a, s32 b, s32 c, s32 d, s32 e);
extern void Battle_SetUnitWindowSelectionFromUnit(s32 a, s32 b);
extern void Sound_PlayMenuEffect(s32 a);
extern void Battle_InitializeUnitAiRuntime(s32 a, u32 b, s32 c);
extern s32 Battle_IsUnitAiScriptWorkerPending(void);
extern void Battle_ReleaseUnitAiRuntime(void);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern s32 Battle_RunUnitDirectionSelection(u8 *a, u8 *h, s32 b, s32 c, s32 d, u32 e);
extern void UnitActor_QueueStateAnimationByUnit(u8 *p, s32 a, s32 b);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *p, s32 a);
#pragma opt_propagation off
s32 ScriptBuiltin_SelectUnitDirection(void *vmContext, u32 functionId)
{
    S *self = vmContext;
    s32 a, c, b, d;
    u8 *h;
    u8 *g;
    s32 t;
    ScriptVm_ReadArguments(self, gScriptBuiltinSelectUnitDirectionArgumentFormat, &a, &b, &c, &d);
    if (Unit_UsesFixedSpriteFacing(a) != 0) {
        if (Battle_UsesAutomaticUnitCommandInput(a) != 0) {
            u32 v = *(u32 *)(Battle_GetContext() + 0xc000 + 0x90c);
            t = 0;
            Task_WaitForInputOrTimeout(v, 4, 1, 0xa9, t);
        }
        Battle_SetUnitWindowSelectionFromUnit(0, 0);
        Sound_PlayMenuEffect(1);
        self->f208 = 1;
        return 2;
    }
    if (Battle_UsesAutomaticUnitCommandInput(a) != 0) {
        if (d != 0) Battle_SetUnitWindowSelectionFromUnit(a, 1);
        if (*(u32 *)(Battle_GetContext() + 0xc000 + 0x92c) == 0) {
            Battle_InitializeUnitAiRuntime(a, *(u32 *)(Battle_GetContext() + 0xc000 + 0x90c), 4);
            t = 1;
        w:
            if (Battle_IsUnitAiScriptWorkerPending() != 0) {
                ((V *)*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c))->f0c(t);
                goto w;
            }
            Battle_ReleaseUnitAiRuntime();
        }
    }
    h = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (h != 0) {
        g = Battle_GetContext();
        self->f208 = Battle_RunUnitDirectionSelection(g + 0x1b8 + 0x9c00, h, b, c, d, *(u32 *)(Battle_GetContext() + 0xc000 + 0x90c));
        if (self->f208 == 0) {
            UnitActor_QueueStateAnimationByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a, 0);
            t = 1;
            goto c1;
        b1:
            ((V *)*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c))->f0c(t);
        c1:
            if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a) == 0) goto b1;
        }
    }
    return 2;
}
