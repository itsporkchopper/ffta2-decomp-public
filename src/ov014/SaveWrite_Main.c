#include "types.h"

typedef struct { u8 p[0x48]; u32 f48; } G;

extern G *Scene_GetRuntimeTaskTable(void);
extern void SoftReset_SetInhibit(s32 a);
extern void FileEntry_SetBackupActivityMarker(s32 a);
extern void SaveData_PausePlayTime(void);
extern s32 Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern s32 SaveWrite_WriteSlot(void *self, s32 h, u16 *out);
extern void OS_ReleaseLockID(u32 a);
extern void Mem_Free(s32 h);
extern void SaveData_ResumePlayTime(void);
extern void SoftReset_ClearInhibit(s32 a);
extern void SaveMenu_ShowTerminalMessage(void *self, s32 a);
extern void SaveWrite_ShowMessageWaitInput(void *self, s32 a, s32 b);
extern void Rand_Init(void);

void SaveWrite_Main(void *self)
{
    u16 w;
    G *g;
    s32 h;
    s32 r;
    g = Scene_GetRuntimeTaskTable();
    SoftReset_SetInhibit(1);
    FileEntry_SetBackupActivityMarker(1);
    SaveData_PausePlayTime();
    h = Mem_AllocFromHeap(5, 0x69c8, 3, 1);
    r = SaveWrite_WriteSlot(self, h, &w);
    OS_ReleaseLockID(w);
    w = 0;
    Mem_Free(h);
    SaveData_ResumePlayTime();
    FileEntry_SetBackupActivityMarker(0);
    SoftReset_ClearInhibit(1);
    if (r != 0) {
        SaveMenu_ShowTerminalMessage(self, 0x90a7);
    } else {
        SaveWrite_ShowMessageWaitInput(self, 0x90be, 0x48);
    }
    Rand_Init();
    g->f48 = 0;
}
