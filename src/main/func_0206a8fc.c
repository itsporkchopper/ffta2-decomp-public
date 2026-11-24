#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char data_0211c604[];
extern s32 func_0206d61c(void);
s32 func_0206a8fc(S *s)
{
    s32 a, b;
    ScriptVm_ReadArguments(s, data_0211c604, &a, &b);
    switch (b) {
    case 0:
        s->f208 = func_0206d61c();
        break;
    case 1:
        s->f208 = 1;
        break;
    case 2:
        s->f208 = 1;
        break;
    }
    return 2;
}
