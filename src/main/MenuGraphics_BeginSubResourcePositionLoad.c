#include "types.h"
extern struct { u32 f0; u32 f4; } data_021301f4;
extern u8 gMenuSubResPosLoadPathFmt[];
extern void MI_CpuFill8(void *, s32, s32);
extern s32 Language_GetResourceCode(void);
extern void OS_SPrintf(char *, void *, s32);
extern u32 FileEntry_Open(char *);
extern u32 FileEntry_GetSize(u32);
extern u32 Mem_AllocSigned(s32, u32);
extern void FileEntry_StartRead(u32, u32, u32);
void MenuGraphics_BeginSubResourcePositionLoad(void)
{
    char buf[0x40];
    u32 n;
    MI_CpuFill8(&data_021301f4, 0, 8);
    OS_SPrintf(buf, gMenuSubResPosLoadPathFmt, Language_GetResourceCode());
    data_021301f4.f0 = FileEntry_Open(buf);
    n = FileEntry_GetSize(data_021301f4.f0);
    data_021301f4.f4 = Mem_AllocSigned(5, n);
    FileEntry_StartRead(data_021301f4.f0, data_021301f4.f4, n);
}
