#include "types.h"
extern void *BattleVisual_FindActiveDisplayByKey();
extern void *BattleVisual_FindNextActiveDisplayByKey(void *);
extern BOOL func_020eea1c(void *);
void *func_020eeaa0(void *a, u32 b)
{
    void *p = BattleVisual_FindActiveDisplayByKey(a, b);
    goto cond;
body:
    if (func_020eea1c(p) != 0) return p;
    p = BattleVisual_FindNextActiveDisplayByKey(p);
cond:
    if (p != 0) goto body;
    return 0;
}
