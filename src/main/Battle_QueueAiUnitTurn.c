#include "types.h"
typedef struct { u8 p[0x10]; u32 f10; u8 p2[4]; u8 b18; u8 b19; u8 b1a; u8 b1b; } T;
extern u8 *Battle_GetContext(void);
extern T *Battle_FindFreeActionCommand(u8 *g);
extern void Battle_AppendActionCommand(u8 *g, T *t);
s32 Battle_QueueAiUnitTurn(u32 a, u8 b)
{
    T *t = Battle_FindFreeActionCommand(Battle_GetContext());
    t->b1b |= 1;
    t->b1a = b;
    Battle_AppendActionCommand(Battle_GetContext(), t);
    t->f10 = 0;
    return 1;
}
