#include "types.h"
typedef struct { u8 pad[0x5a]; u8 f5a; } H;
typedef struct { u8 pad[0xc]; void (*f0c)(s32 a); } V;
extern const char gScriptBuiltinFadeOutAndRemoveUnitArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern H *UnitActor_FindByUnit(u8 *a, s32 b);
extern void UnitActor_SetAlpha(void *p, s32 a);
extern s32 UiWindow_GetSharedMessageWindowUnit(s32 a);
extern s32 UiWindow_GetSharedMessageWindowState(s32 a);
extern void Battle_SetUnitWindowSelection(s32 a, s32 b, s32 c, s32 d);
extern void UnitActor_Release(u8 *p, void *h);
extern void Unit_RemoveFromBattle(s32 a);
s32 ScriptBuiltin_FadeOutAndRemoveUnit(void *self, u32 functionId)
{
    s32 a, b;
    H *h;
    s32 v, i, t, z;
    s32 r;
    ScriptVm_ReadArguments(self, gScriptBuiltinFadeOutAndRemoveUnitArgumentFormat, &a, &b);
    h = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    v = h->f5a;
    if (h != 0) {
        t = 1;
    w:
        v -= b;
        if (v > 0) {
            UnitActor_SetAlpha(h, (u8)v);
            ((V *)*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c))->f0c(t);
            goto w;
        }
        i = 0;
        t = 1;
        z = 0;
        v = 1;
        goto cond;
    body:
        r = UiWindow_GetSharedMessageWindowUnit(i);
        if (r != 0 && r == a) {
            if (UiWindow_GetSharedMessageWindowState(i) != 6 && UiWindow_GetSharedMessageWindowState(i) != 0) {
                Battle_SetUnitWindowSelection(z, z, i, z);
                ((V *)*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c))->f0c(v);
            }
        w2:
            if (UiWindow_GetSharedMessageWindowState(i) != 6 && UiWindow_GetSharedMessageWindowState(i) != 0) {
                ((V *)*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c))->f0c(t);
                goto w2;
            }
        }
        i++;
    cond:
        if (i < 2) goto body;
        UnitActor_Release(Battle_GetContext() + 0x1b8 + 0x9c00, h);
        Unit_RemoveFromBattle(a);
    }
    return 2;
}
