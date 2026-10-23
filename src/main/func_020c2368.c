#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void func_01ff9218(void *, const char *, ...);

extern const char data_0211d47c[];
extern s32 func_020475bc(s8, s8);
s32 func_020c2368(S *s)
{
    s32 a, b;
    func_01ff9218(s, data_0211d47c, &a, &b);
    s->f208 = func_020475bc(a, b);
    return 2;
}
