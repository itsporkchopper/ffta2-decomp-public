#include "types.h"

typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
extern const char gBattleAbtScriptPathFmt[];
extern s32 FileEntry_HasFreeSlot(void);
extern void OS_SPrintf(char *, const char *, s32);
extern s32 FileEntry_Open(char *);
extern s32 FileEntry_GetSize(void);
extern s32 Mem_AllocHeap5(void);
extern void FileEntry_StartRead(s32, s32, s32);
extern s32 FileEntry_IsDone(s32);
extern void FileEntry_Close(s32);
extern void ScriptVm_Create(s32, s32, void *);
extern void BattleScript_DispatchNative(void);

void BattleScript_LoadProgramAndCreateVm(T *t, s32 a)
{
    char buf[0x80];
    s32 m, h, n;

w1:
    if (FileEntry_HasFreeSlot() <= 0) {
        t->f0c(1);
        goto w1;
    }
    OS_SPrintf(buf, gBattleAbtScriptPathFmt, a);
    h = FileEntry_Open(buf);
    n = FileEntry_GetSize();
    m = Mem_AllocHeap5();
    FileEntry_StartRead(h, m, n);
w2:
    if (FileEntry_IsDone(h) == 0) {
        t->f0c(1);
        goto w2;
    }
    FileEntry_Close(h);
    ScriptVm_Create(m, 0x800, BattleScript_DispatchNative);
}
