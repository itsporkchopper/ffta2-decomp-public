#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char data_0211c63c[];
extern void func_02097f74(s32, u8 *, u8 *);
s32 func_0206b1b8(S *s)
{
    s32 a;
    u8 b1, b0;
    ScriptVm_ReadArguments(s, data_0211c63c, &a);
    func_02097f74(a, &b1, &b0);
    s->f208 = b0;
    return 2;
}
