#include "types.h"

extern const char gEventMidiPakPath[];
extern s32 func_02093c4c(void);
extern void func_0204222c(s32, const char *, s32, s32);

void func_02098ea4(s32 a)
{
    s32 b = 6;
    if (a == 1) b = 8;
    if (a == 0x11) b = 9;
    func_0204222c(func_02093c4c(), gEventMidiPakPath, a, b);
}
