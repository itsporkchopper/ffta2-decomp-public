#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
typedef struct { u16 id; u8 pad[0x1a]; } E;
typedef struct { u8 pad0[6]; s16 n; u8 pad8[0x10]; E e[1]; } H;
extern void *gBattleCurrentUnitAiRuntime;
extern const char gScriptBuiltinFindAiAbilityByFilterArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern H *Battle_GetCurrentAiAbilityList(void *);
extern s32 Ability_HasEffectOperation9F(s32);
extern s32 Ability_HasEffectOperation0F(s32);
extern s32 Ability_HasEffectOperation2COr3DOr0C(s32);
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
s32 ScriptBuiltin_FindAiAbilityByFilter(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 mode;
    s32 i;
    H *h;
    i = (s32)gBattleCurrentUnitAiRuntime;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinFindAiAbilityByFilterArgumentFormat, &mode);
    h = Battle_GetCurrentAiAbilityList((void *)i);
    switch (mode) {
    case 0:
        i = 0;
        vmView->f208 = 0;
        goto c0;
    t0:
        if (Ability_HasEffectOperation9F(h->e[i].id) != 0) {
            vmView->f208 = h->e[i].id;
            goto end;
        }
        i++;
    c0:
        if (i < h->n) goto t0;
        h = 0;
        goto end;
    case 1: {
        E *b;
        i = 0;
        vmView->f208 = 0;
        b = (E *)((u8 *)h + 0x18);
        goto c1;
    t1:
        if (b[i].id == 0x25a) {
            vmView->f208 = b[i].id;
            goto end;
        }
        i++;
    c1:
        if (i < ((volatile H *)h)->n) goto t1;
        b = 0;
        goto end;
    }
    case 2:
        i = 0;
        vmView->f208 = 0;
        goto c2;
    t2:
        if (Ability_HasEffectOperation0F(h->e[i].id) != 0) {
            vmView->f208 = h->e[i].id;
            goto end;
        }
        i++;
    c2:
        if (i < h->n) goto t2;
        h = 0;
        goto end;
    case 3:
        i = 0;
        vmView->f208 = 0;
        goto c3;
    t3:
        if (Ability_HasEffectOperation2COr3DOr0C(h->e[i].id) != 0) {
            vmView->f208 = h->e[i].id;
            goto end;
        }
        i++;
    c3:
        if (i < h->n) goto t3;
        goto end;
    }
end:
    return 2;
}
