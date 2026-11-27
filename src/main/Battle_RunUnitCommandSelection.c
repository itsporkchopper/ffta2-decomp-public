#include "types.h"
typedef struct { u8 pad[0xc]; void (*cb)(s32); } M;
typedef struct { u32 f0; u8 pad[0xc]; u32 f10 : 6; } A;
typedef struct { u32 f0; u8 pad[8]; u32 fc; } B;
extern void BattleMenu_CreateChoiceHost(void *a);
extern void BattleMenu_CopyChoiceResult(void *a);
extern void BattleMenu_CopyChoiceConfiguration(void *a);
extern void Battle_SetUnitWindowSelectionFromUnit(u32 a, s32 b);
void Battle_RunUnitCommandSelection(A *a, B *b, M *c)
{
    BOOL r4 = a->f10 == 0xb;
    BattleMenu_CreateChoiceHost(a);
    c->cb(1);
    for (;;) {
        BattleMenu_CopyChoiceResult(b);
        BattleMenu_CopyChoiceConfiguration(a);
        if (b->f0 != 0) return;
        if (r4) Battle_SetUnitWindowSelectionFromUnit(b->fc, 0);
        c->cb(1);
    }
}
