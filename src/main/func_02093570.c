#include "types.h"
typedef struct { s32 f[5]; } G;
extern G data_0212ef24;
extern u8 gEventAllRomIndexPath[], gEventMessageIndexInitPathFmt[], gBtScrAllRomIndexPath[], gEventMidiRomIndexPath[], gEventSeRomIndexPath[];
extern s32 func_020a3f8c();
extern s32 func_0201d63c();
extern void OS_SPrintf();
void func_02093570(void)
{
    u8 buf[0x40];
    data_0212ef24.f[0] = func_020a3f8c(gEventAllRomIndexPath, 9, 1);
    OS_SPrintf(buf, gEventMessageIndexInitPathFmt, func_0201d63c());
    data_0212ef24.f[1] = func_020a3f8c(buf, 9, 1);
    data_0212ef24.f[2] = func_020a3f8c(gBtScrAllRomIndexPath, 9, 1);
    data_0212ef24.f[3] = func_020a3f8c(gEventMidiRomIndexPath, 9, 1);
    data_0212ef24.f[4] = func_020a3f8c(gEventSeRomIndexPath, 9, 1);
}
