#include "types.h"
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_AreAllQueuesEmpty();
BOOL Battle_AreResourceAndActorQueuesEmpty(void)
{
    s32 r = 0;
    s32 t;
    if (*(s32 *)(Battle_GetContext() + 0x3dd0) == 0) {
        if (Battle_GetContext() == 0) {
            t = 1;
        } else {
            t = UnitActor_AreAllQueuesEmpty(Battle_GetContext() + 0x1b8 + 0x9c00);
        }
        if (t != 0) r = 1;
    }
    return r != 0;
}
