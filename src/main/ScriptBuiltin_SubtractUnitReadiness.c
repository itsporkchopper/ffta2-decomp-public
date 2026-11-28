#include "types.h"
typedef struct { u8 pad[0x12]; s16 f12; } T;
extern const char gScriptBuiltinSubtractUnitReadinessArgumentFormatStorage[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern T *Unit_GetProperty(s32 a, s32 b);
extern u8 *Battle_GetContext(void);
static inline s32 z(s32 a) { return Unit_GetProperty(a, 6) == 0; }
s32 ScriptBuiltin_SubtractUnitReadiness(void *self, u32 functionId)
{
    s32 a, b;
    T *t;
    ScriptVm_ReadArguments(self, gScriptBuiltinSubtractUnitReadinessArgumentFormatStorage, &a, &b);
    if (!z(a)) {
        t = Unit_GetProperty(a, 1);
        t->f12 = t->f12 - b;
        if (t->f12 < 0) t->f12 = 0;
        *(s32 *)(Battle_GetContext() + 0xc000 + 0x914) = a;
    }
    return 2;
}
