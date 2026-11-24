#include "types.h"

extern const char gBgmStreamPathFmt[];
extern void OS_SPrintf(char *, const char *, s32);
extern void func_02020b68(char *);
extern void func_02020edc(s32);

void func_02098db0(s32 a, s32 b)
{
    char buf[0x40];
    if (a == 0) a = 0x19;
    OS_SPrintf(buf, gBgmStreamPathFmt, a);
    func_02020b68(buf);
    func_02020edc(b);
}
