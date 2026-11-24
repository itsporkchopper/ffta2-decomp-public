#include "types.h"
typedef struct { s32 f[5]; } G;
extern G data_0212ef24;
extern u8 gEventMessageIndexReloadPathFmt[];
extern s32 func_020a3f8c();
extern s32 func_0201d63c();
extern void OS_SPrintf();
extern void Mem_Free();
void func_02093694(void)
{
    u8 buf[0x40];
    if (data_0212ef24.f[1] != 0) {
        Mem_Free();
        data_0212ef24.f[1] = 0;
    }
    OS_SPrintf(buf, gEventMessageIndexReloadPathFmt, func_0201d63c());
    data_0212ef24.f[1] = func_020a3f8c(buf, 9, 0);
}
