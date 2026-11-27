#include "types.h"
extern void *func_020fadf0(void *);
extern void *func_020fadf8(void *);
extern void BattleMapObject_SetAuxPlaybackEnabled(void *, u32, u32);
void BattleMapObject_SetAllAuxPlaybackEnabled(void *o, u32 x)
{
    void *p = func_020fadf0(o);
    goto cond;
body:
    BattleMapObject_SetAuxPlaybackEnabled(p, x, 1);
    p = func_020fadf8(p);
cond:
    if (p != 0) goto body;
}
