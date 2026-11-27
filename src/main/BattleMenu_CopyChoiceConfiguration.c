#include "types.h"

typedef struct { u32 a, b, c, d; u32 e; } V5;
extern V5 gBattleMenuChoiceConfiguration;

void BattleMenu_CopyChoiceConfiguration(V5 *p)
{
    V5 *s = &gBattleMenuChoiceConfiguration;
    if (p) {
        *p = *s;
        p->e &= ~0x40;
    }
}
