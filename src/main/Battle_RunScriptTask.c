#include "types.h"
extern u8 *Battle_GetContext(void);
extern void Battle_ResetUnitAiRuntimeState(void);
extern void Battle_InitializeTileSearchQueueAndBuffer(void);
extern void Battle_CreateContext(void *m);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 ScriptVm_ResumeAfterDelay(void *h);
extern void Battle_SetUnitSelectionEnabled(s32 a);
extern s32 FileEntry_HasFreeSlot(void);
extern s32 FileEntry_Open(void *a);
extern s32 FileEntry_GetSize(s32 a);
extern void FileEntry_StartRead(s32 a, void *b, s32 c);
extern s32 FileEntry_IsDone(s32 a);
extern void FileEntry_Close(s32 a);
extern void ScriptVm_BindProgram(void *a, void *b, s32 c, void *d);
extern void ScriptVm_PrepareEntryCall(void *a, void *b, s32 c);
extern void Battle_DestroyContext(void);
extern void BattleScript_DispatchBuiltinOrNative(void);
extern u8 gBattleReplacementScriptEntryArgumentFormat[];
typedef struct { u8 pad[0xc]; void (*cb)(s32); } M;
typedef struct { u8 pad[0x2c4]; void *f2c4; u8 pad2[8]; u32 *f2d0; void *f2d4; } H;
#define HH (*(H **)(Battle_GetContext() + 0xc910))
void Battle_RunScriptTask(M *m)
{
    u8 buf[0x218];
    s32 r;
    u8 *b;
    s32 r7;
    void *r4;
    Battle_ResetUnitAiRuntimeState();
    Battle_InitializeTileSearchQueueAndBuffer();
    Battle_CreateContext(m);
    MI_CpuFill8(buf, 0, 0x218);
    for (;;) {
        if (Battle_GetContext() == 0) break;
        HH->f2d0 = (u32 *)buf;
        *(M **)buf = m;
        r = ScriptVm_ResumeAfterDelay(HH);
        if (r == 0) break;
        if (r == 3) {
            b = Battle_GetContext();
            *(u8 *)(b + 0xc93c) = *(s8 *)(b + 0xc93c) + 1;
            Battle_SetUnitSelectionEnabled(0);
            for (;;) { if (FileEntry_HasFreeSlot() > 0) break; m->cb(1); }
            r4 = HH->f2c4;
            r7 = FileEntry_Open(HH->f2d4);
            FileEntry_StartRead(r7, r4, FileEntry_GetSize(r7));
            for (;;) { if (FileEntry_IsDone(r7) != 0) break; m->cb(1); }
            FileEntry_Close(r7);
            MI_CpuFill8(HH, 0, 0x2dc);
            ScriptVm_BindProgram(HH, r4, 0x400, BattleScript_DispatchBuiltinOrNative);
            ScriptVm_PrepareEntryCall(HH, gBattleReplacementScriptEntryArgumentFormat, 0);
            b = Battle_GetContext();
            *(u8 *)(b + 0xc93c) = *(s8 *)(b + 0xc93c) - 1;
        }
        m->cb(1);
    }
    Battle_DestroyContext();
}
