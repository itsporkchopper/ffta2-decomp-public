#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptSetItemIconRendererEnabledArgumentFormat[];
extern void *Mem_AllocHeap5(s32);
extern void ItemIconRenderer_Init(void *);
extern s32 ItemIconRenderer_AreLoadsComplete(void *);
extern void ItemIconRenderer_DestroyOwned(void *);
typedef struct { void (*f)(s32); } X;
typedef struct { struct { u8 pad[0xc]; void (*f)(s32); } *vt; u8 pad[0x11c]; void *f120; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 BattleScriptNative_SetItemIconRendererEnabled(S *s)
{
    s32 a;
    W *w = s->f2d0;
    ScriptVm_ReadArguments(s, gBattleScriptSetItemIconRendererEnabledArgumentFormat, &a);
    if (a != 0) {
        if (w->f120 == 0) {
            w->f120 = Mem_AllocHeap5(0x118);
            ItemIconRenderer_Init(w->f120);
            goto c1;
b1:
            w->vt->f(1);
c1:
            if (ItemIconRenderer_AreLoadsComplete(w->f120) == 0) goto b1;
        }
    } else {
        if (w->f120 != 0) {
            goto c2;
b2:
            w->vt->f(1);
c2:
            if (ItemIconRenderer_AreLoadsComplete(w->f120) == 0) goto b2;
            ItemIconRenderer_DestroyOwned(w->f120);
            w->f120 = 0;
        }
    }
    return 2;
}
