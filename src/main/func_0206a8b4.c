#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char data_0211c600[];
extern void func_020e70ac(void);
extern void func_020e70fc(void);
extern void func_020e7098(void);
s32 func_0206a8b4(S *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211c600, &a);
    if (a != 0) {
        func_020e70ac();
        func_020e70fc();
    } else {
        func_020e7098();
    }
    return 2;
}
