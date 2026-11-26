#include "types.h"
typedef struct N { struct N *next; u32 a, b, c; void *d; } N;
typedef struct { u8 pad[0x220]; N *list; } S;
typedef struct { u8 pad[8]; S *s; } O;
extern const char gScriptFunctionTaskEmptyArgumentFormat[];
extern void ScriptVm_PushArguments(S *, const char *);
extern void ScriptVm_CallFunction(S *, u32, u32);
void ScriptVm_RunFunctionTask(O *o)
{
    N *n;
    S *s;
    s = o->s;
    n = s->list;
    goto cond;
body:
    if (n->d == o) goto done;
    n = n->next;
cond:
    if (n != 0) goto body;
done:
    if (n == 0) return;
    ScriptVm_PushArguments(s, gScriptFunctionTaskEmptyArgumentFormat);
    ScriptVm_CallFunction(s, n->c, 1);
}
