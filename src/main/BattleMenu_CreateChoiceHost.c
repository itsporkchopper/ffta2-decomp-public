#include "types.h"

typedef struct { u32 a, b, c, d; u32 e; } V5;
extern V5 gBattleMenuChoiceConfiguration;
extern u32 data_021310fc;
extern void BattleMenu_HandleChoiceHostMessage(void);
extern s32 UiObj_Create(s32 a, s32 b, void *c, void *d);

s32 BattleMenu_CreateChoiceHost(V5 *p)
{
    u32 args[3];
    if (data_021310fc != 0) {
        return 0;
    }
    args[0] = 0;
    args[1] = (u32)p;
    gBattleMenuChoiceConfiguration = *p;
    return UiObj_Create(0, 0x7e8, BattleMenu_HandleChoiceHostMessage, args);
}
