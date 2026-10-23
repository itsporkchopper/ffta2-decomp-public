#include "types.h"

extern const char data_0211ce44[];
extern void func_02006be8(char *, const char *, s32);
extern void func_02020b68(char *);
extern void func_02020edc(s32);

void func_02098db0(s32 a, s32 b)
{
    char buf[0x40];
    if (a == 0) a = 0x19;
    func_02006be8(buf, data_0211ce44, a);
    func_02020b68(buf);
    func_02020edc(b);
}
