#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char data_0211c63c[];
extern void Unit_GetReplacementChanceAndStockRecordId(s32, u8 *, u8 *);
s32 ScriptBuiltin_GetReplacementStockRecordId(S *s)
{
    s32 a;
    u8 b1, b0;
    ScriptVm_ReadArguments(s, data_0211c63c, &a);
    Unit_GetReplacementChanceAndStockRecordId(a, &b1, &b0);
    s->f208 = b0;
    return 2;
}
