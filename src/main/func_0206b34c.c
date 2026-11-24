#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0xc90c]; Vt *vt; u8 pad2[0x30]; u8 *f940; } G;
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern G *Battle_GetContext(void);
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211c658[];
extern s32 func_02066990(s32, Vt *);
s32 func_0206b34c(S *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211c658, &a);
    s->f208 = func_02066990(a, Battle_GetContext()->vt);
    return 2;
}
