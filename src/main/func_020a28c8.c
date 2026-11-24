#include "types.h"
extern char gSoundCommonSdatPathFmt[];
extern void OS_SPrintf(char *, const char *, u32);
extern u32 func_020424ec(char *);
extern u32 func_020421f4(char *, u32);
u32 func_020a28c8(u32 a, u32 b, u32 c) {
    char buf[0x40];
    OS_SPrintf(buf, gSoundCommonSdatPathFmt, a);
    if (c == 3) {
        return func_020424ec(buf);
    }
    return func_020421f4(buf, b);
}
