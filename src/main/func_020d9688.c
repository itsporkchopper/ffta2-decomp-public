#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211ddc0[];
typedef struct { u8 pad[0x26]; u16 h26; } T;
s32 func_020d9688(void *s)
{
    T *t;
    s32 a;
    ScriptVm_ReadArguments(s, data_0211ddc0, &t, &a);
    t->h26 = a;
    return 2;
}
