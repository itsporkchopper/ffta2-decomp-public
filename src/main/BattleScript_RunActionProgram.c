#include "types.h"
#include "script_vm.h"
#include "task.h"
#include "unit_actor_afterimage.h"

typedef struct { u8 pad[0xc]; void (*yield)(s32); } T;
typedef struct { u8 pad[0x34]; u8 b34; u8 pad2[3]; s32 f38; } Q;
typedef struct {
    T *yieldTask;
    u8 pad4[4];
    Q *f8;
    u8 pad[0x110];
    UnitActorAfterimage *afterimageList;
    void *itemIconRenderer;
    u32 *unitList;
} S;

extern struct { TaskRecord *task; u32 counter; } gBattleScriptCounterTaskState;
extern const char gBattleScriptActionProgramEntryArgumentFormat[];
extern ScriptVm *BattleScript_LoadProgramAndCreateVm(T *, s32);
extern void strcpy(char *, s32);
extern void Mem_Free(u32 ptr);
extern s32 FileEntry_Open(char *);
extern s32 FileEntry_GetSize(void *entry);
extern s32 Mem_AllocHeap5(s32 signedSize);
extern void FileEntry_StartRead(s32, s32, s32);
extern s32 FileEntry_IsDone(s32);
extern void FileEntry_Close(s32);
extern s32 Battle_CountActionUnitEntries(Q *);
extern UnitActorAfterimage *List_Remove(UnitActorAfterimage *, UnitActorAfterimage *);
extern void ItemIconRenderer_DestroyOwned(void *renderer);
extern ScriptVmNativeFunction BattleScript_DispatchNative;

void BattleScript_RunActionProgram(S *self, s32 scriptResourceId, ScriptVm *scriptVm, u32 flag)
{
    char scriptPath[0x80];
    s32 st, programBuffer;
    Q *q;
    UnitActorAfterimage *afterimages;
    UnitActorAfterimage *nextAfterimages;

    gBattleScriptCounterTaskState.task = 0;
    if (scriptVm == 0) {
        scriptVm = BattleScript_LoadProgramAndCreateVm(self->yieldTask, scriptResourceId);
    }
    scriptVm->clientContext = self;
    st = 2;
top:
    if (st == 3) {
        strcpy(scriptPath, (s32)scriptVm->replacementProgramPath);
        Mem_Free((u32)ScriptVm_Destroy(scriptVm));
        scriptVm = (ScriptVm *)FileEntry_Open(scriptPath);
        st = FileEntry_GetSize(scriptVm);
        programBuffer = Mem_AllocHeap5(st);
        FileEntry_StartRead((s32)scriptVm, programBuffer, st);
        st = 1;
w2:
        if (FileEntry_IsDone((s32)scriptVm) == 0) {
            self->yieldTask->yield(st);
            goto w2;
        }
        FileEntry_Close((s32)scriptVm);
        scriptVm = ScriptVm_Create((ScriptVmProgram *)programBuffer, 0x800, BattleScript_DispatchNative);
        scriptVm->clientContext = self;
        st = 2;
    }
    if (flag == 0 && st == 2) {
        q = self->f8;
        ScriptVm_PrepareEntryCall(scriptVm, gBattleScriptActionProgramEntryArgumentFormat, q->f38, q->b34, Battle_CountActionUnitEntries(q));
    }
    st = ScriptVm_ResumeAfterDelay(scriptVm);
    if (st != 0) {
        self->yieldTask->yield(1);
        goto top;
    }
    if (self->unitList != 0) {
        Mem_Free((u32)self->unitList);
    }
    afterimages = self->afterimageList;
    goto cond;
body:
    nextAfterimages = afterimages->next;
    self->afterimageList = List_Remove(self->afterimageList, afterimages);
    UnitActorAfterimage_Destroy(afterimages);
    afterimages = nextAfterimages;
cond:
    if (afterimages != 0) goto body;
    if (self->itemIconRenderer != 0) {
        ItemIconRenderer_DestroyOwned(self->itemIconRenderer);
    }
    if (gBattleScriptCounterTaskState.task != 0) {
        Task_Kill(gBattleScriptCounterTaskState.task);
    }
    Mem_Free((u32)ScriptVm_Destroy(scriptVm));
}
