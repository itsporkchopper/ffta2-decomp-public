#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char data_0211c62c[];
extern void func_02082154(s32, s32, s32);
extern void func_02082388(s32, s32, s32, s32, s32);
s32 func_0206b024(S *s)
{
    s32 a, b;
    ScriptVm_ReadArguments(s, data_0211c62c, &b);
    if (b != 0) {
        func_02082154(Battle_GetContext(), 0, *(s32 *)(Battle_GetContext() + 0xc90c));
    } else {
        func_02082388(Battle_GetContext(), *(s32 *)(Battle_GetContext() + 0xc90c), 0, 0, 0);
    }
    return 2;
}
