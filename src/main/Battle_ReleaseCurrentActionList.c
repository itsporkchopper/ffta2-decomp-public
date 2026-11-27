#include "types.h"
typedef struct { u8 pad[0xc91c]; u32 f91c; } G;
extern G *Battle_GetContext(void);
extern void Battle_ReleaseActionList(u32);
void Battle_ReleaseCurrentActionList(void)
{
    if (Battle_GetContext() == 0) return;
    if (Battle_GetContext()->f91c == 0) return;
    Battle_ReleaseActionList(Battle_GetContext()->f91c);
    Battle_GetContext()->f91c = 0;
}
