#include "types.h"
#include "script_vm.h"

typedef struct { u8 pad[0xc]; void (*yield)(s32); } T;
extern const char gBattleAbtScriptPathFmt[];
extern s32 FileEntry_HasFreeSlot(void);
extern void OS_SPrintf(char *, const char *, s32);
extern s32 FileEntry_Open(char *);
extern s32 FileEntry_GetSize(s32 entry);
extern s32 Mem_AllocHeap5(s32 signedSize);
extern void FileEntry_StartRead(s32, s32, s32);
extern s32 FileEntry_IsDone(s32);
extern void FileEntry_Close(s32);
extern ScriptVmNativeFunction BattleScript_DispatchNative;

void *BattleScript_LoadProgramAndCreateVm(T *yieldTask, s32 scriptResourceId)
{
    char scriptPath[0x80];
    s32 programBuffer, fileEntry, programSize;

w1:
    if (FileEntry_HasFreeSlot() <= 0) {
        yieldTask->yield(1);
        goto w1;
    }
    OS_SPrintf(scriptPath, gBattleAbtScriptPathFmt, scriptResourceId);
    fileEntry = FileEntry_Open(scriptPath);
    programSize = FileEntry_GetSize(fileEntry);
    programBuffer = Mem_AllocHeap5(programSize);
    FileEntry_StartRead(fileEntry, programBuffer, programSize);
w2:
    if (FileEntry_IsDone(fileEntry) == 0) {
        yieldTask->yield(1);
        goto w2;
    }
    FileEntry_Close(fileEntry);
    return ScriptVm_Create(programBuffer, 0x800, BattleScript_DispatchNative);
}
