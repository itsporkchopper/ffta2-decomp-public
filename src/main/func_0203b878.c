#include "types.h"
typedef struct { u8 pad[0x21a]; s16 f21a; } S;
extern const char data_0211c000[];
extern void func_01ff9218(void *, const char *, ...);
s32 func_0203b878(S *s)
{
    s32 a;
    func_01ff9218(s, data_0211c000, &a);
    s->f21a = a;
    return 1;
}
