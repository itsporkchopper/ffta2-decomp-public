#include "types.h"

typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
typedef struct { u8 pad[0x34]; u8 b34; u8 pad2[3]; s32 f38; } Q;
typedef struct Node { struct Node *next; } Node;
typedef struct {
    T *f0;
    u8 pad4[4];
    Q *f8;
    u8 pad[0x110];
    Node *f11c;
    s32 f120;
    s32 f124;
} S;
typedef struct { u8 pad[0x2d0]; S *f2d0; s32 f2d4; } O;

extern s32 gBattleScriptCounterTaskState;
extern const char gBattleScriptActionProgramEntryArgumentFormat[];
extern O *BattleScript_LoadProgramAndCreateVm(T *, s32);
extern void strcpy(char *, s32);
extern void ScriptVm_Destroy(O *);
extern void Mem_Free(void);
extern s32 FileEntry_Open(char *);
extern s32 FileEntry_GetSize(void);
extern s32 Mem_AllocHeap5(void);
extern void FileEntry_StartRead(s32, s32, s32);
extern s32 FileEntry_IsDone(s32);
extern void FileEntry_Close(s32);
extern O *ScriptVm_Create(s32, s32, void *);
extern s32 Battle_CountActionUnitEntries(Q *);
extern void ScriptVm_PrepareEntryCall(O *, const char *, s32, s32, s32);
extern s32 ScriptVm_ResumeAfterDelay(O *);
extern Node *List_Remove(Node *, Node *);
extern void UnitActorAfterimage_Destroy(Node *);
extern void ItemIconRenderer_DestroyOwned(void);
extern void Task_Kill(void);
extern void BattleScript_DispatchNative(void);

void BattleScript_RunActionProgram(S *self, s32 b, O *o, Node *flag)
{
    char buf[0x80];
    s32 st, m;
        Q *q;

    gBattleScriptCounterTaskState = 0;
    if (o == 0) {
        o = BattleScript_LoadProgramAndCreateVm(self->f0, b);
    }
    o->f2d0 = self;
    st = 2;
top:
    if (st == 3) {
        strcpy(buf, o->f2d4);
        ScriptVm_Destroy(o);
        Mem_Free();
        o = (O *)FileEntry_Open(buf);
        st = FileEntry_GetSize();
        m = Mem_AllocHeap5();
        FileEntry_StartRead((s32)o, m, st);
        st = 1;
w2:
        if (FileEntry_IsDone((s32)o) == 0) {
            self->f0->f0c(st);
            goto w2;
        }
        FileEntry_Close((s32)o);
        o = ScriptVm_Create(m, 0x800, BattleScript_DispatchNative);
        o->f2d0 = self;
        st = 2;
    }
    if (flag == 0 && st == 2) {
        q = self->f8;
        ScriptVm_PrepareEntryCall(o, gBattleScriptActionProgramEntryArgumentFormat, q->f38, q->b34, Battle_CountActionUnitEntries(q));
    }
    st = ScriptVm_ResumeAfterDelay(o);
    if (st != 0) {
        self->f0->f0c(1);
        goto top;
    }
    if (self->f124 != 0) {
        Mem_Free();
    }
    flag = self->f11c;
    goto cond;
body:
    st = (s32)flag->next;
    self->f11c = List_Remove(self->f11c, flag);
    UnitActorAfterimage_Destroy(flag);
    flag = (Node *)st;
cond:
    if (flag != 0) goto body;
    if (self->f120 != 0) {
        ItemIconRenderer_DestroyOwned();
    }
    if (gBattleScriptCounterTaskState != 0) {
        Task_Kill();
    }
    ScriptVm_Destroy(o);
    Mem_Free();
}
