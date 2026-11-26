#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptCreateItemIconInstanceArgumentFormat[];
extern void *Mem_AllocHeap5(s32);
extern void ItemIconRenderer_RetainResource(void *, u32);
extern s32 ItemIconRenderer_AreLoadsComplete(void *);
extern void ItemIconInstance_Init(void *, void *, u32);
extern void ItemIconRenderer_AddInstance(void *, void *);
typedef struct { struct { u8 pad[0xc]; void (*f)(s32); } *vt; u8 pad[0x11c]; void *f120; } W;
typedef struct { u8 pad[0x208]; void *f208; u8 pad2[0xc4]; W *f2d0; } S;
s32 BattleScriptNative_CreateItemIconInstance(S *s)
{
    s32 a;
    void *p;
    W *w = s->f2d0;
    ScriptVm_ReadArguments(s, gBattleScriptCreateItemIconInstanceArgumentFormat, &a);
    ItemIconRenderer_RetainResource(w->f120, (u16)a);
    goto cond;
body:
    w->vt->f(1);
cond:
    if (ItemIconRenderer_AreLoadsComplete(w->f120) == 0) goto body;
    p = Mem_AllocHeap5(0x38);
    ItemIconInstance_Init(w->f120, p, (u16)a);
    ItemIconRenderer_AddInstance(w->f120, p);
    s->f208 = p;
    return 2;
}
