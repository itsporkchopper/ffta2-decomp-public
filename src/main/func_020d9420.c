#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dd94[];
extern void *Mem_AllocHeap5(s32);
extern void func_02103c4c(void *, u32);
extern s32 func_02103d6c(void *);
extern void func_02103d94(void *, void *, u32);
extern void func_02103de0(void *, void *);
typedef struct { struct { u8 pad[0xc]; void (*f)(s32); } *vt; u8 pad[0x11c]; void *f120; } W;
typedef struct { u8 pad[0x208]; void *f208; u8 pad2[0xc4]; W *f2d0; } S;
s32 func_020d9420(S *s)
{
    s32 a;
    void *p;
    W *w = s->f2d0;
    ScriptVm_ReadArguments(s, data_0211dd94, &a);
    func_02103c4c(w->f120, (u16)a);
    goto cond;
body:
    w->vt->f(1);
cond:
    if (func_02103d6c(w->f120) == 0) goto body;
    p = Mem_AllocHeap5(0x38);
    func_02103d94(w->f120, p, (u16)a);
    func_02103de0(w->f120, p);
    s->f208 = p;
    return 2;
}
