#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char data_0211c5b8[];
extern void Map_SetTileHighlightCode(s32, s32, s32);
extern void func_02090550(s32);
s32 func_0206a234(S *s)
{
    s32 a, b, c;
    ScriptVm_ReadArguments(s, data_0211c5b8, &a, &b, &c);
    Map_SetTileHighlightCode((u8)b, (u8)c, (u8)a);
    func_02090550(1);
    return 2;
}
