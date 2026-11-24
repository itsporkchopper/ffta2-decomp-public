#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void func_01ff9218(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern s32 func_0208abb8(void);
s32 func_0206b2b4(S *s)
{
    s->f208 = func_0208abb8();
    return 2;
}
