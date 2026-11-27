#include "types.h"

typedef struct T { u8 pad[0xc]; void (*f0c)(u32); } T;
typedef struct F { u32 lo : 12; s32 f : 1; u32 rest : 19; } F;

extern F *SaveData_GetSecondaryBlockThunk(void);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 EventScript_GetEntryDataHeaderValue(u32 a);
extern void UiWindow_CreateBattleStartTextSequenceModeOneIfAbsent(u32 *p);
extern s32 UiWindow_IsBattleStartTextSequenceAbsent(void);

s32 Scene_RunBattleStartTextSequenceAndWait(T *t)
{
    u32 b[2];
    if (SaveData_GetSecondaryBlockThunk()->f == 0) return 0;
    MI_CpuFill8(b, 0, 8);
    b[0] = EventScript_GetEntryDataHeaderValue(3);
    UiWindow_CreateBattleStartTextSequenceModeOneIfAbsent(b);
    for (;;) {
        if (UiWindow_IsBattleStartTextSequenceAbsent() != 0) break;
        t->f0c(1);
    }
    return 0;
}
