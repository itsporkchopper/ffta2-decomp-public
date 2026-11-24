#include "types.h"
extern void ScriptVm_PushArgumentsV(void *, const char *, char *);
void ScriptVm_PushArguments(void *o, const char *fmt, ...) {
    char *ap = (char *)((u32)&fmt & ~3) + 4;
    ScriptVm_PushArgumentsV(o, fmt, (char *)&ap);
}
