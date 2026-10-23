#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void func_01ff9218(void *, const char *, ...);
extern s32 func_020672ec(void);
extern const char data_0211c60c[];
s32 func_0206a960(S *s)
{
    func_01ff9218(s, data_0211c60c, func_020672ec() + 0xc918);
    return 2;
}
