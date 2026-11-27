#include "types.h"
extern void *BattleVisual_FindActiveDisplayByKey();
extern void *BattleVisual_FindNextActiveDisplayByKey(void *);
extern BOOL BattleVisual_IsNumericDisplayNode(void *);
void *BattleVisual_FindActiveNumericDisplayByKey(void *a, u32 b)
{
    void *p = BattleVisual_FindActiveDisplayByKey(a, b);
    goto cond;
body:
    if (BattleVisual_IsNumericDisplayNode(p) != 0) return p;
    p = BattleVisual_FindNextActiveDisplayByKey(p);
cond:
    if (p != 0) goto body;
    return 0;
}
