#include "types.h"
extern void BattleScript_RunActionProgram(u32, u32, u32, u32);
typedef struct { u32 a, b, c; } S;
void BattleScript_RunActionProgramTask(u8 *self)
{
    S *s = *(S **)(self + 8);
    BattleScript_RunActionProgram(s->b, 0, s->a, 1);
    s->c = 1;
}
