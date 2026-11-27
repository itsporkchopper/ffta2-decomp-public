#include "types.h"
extern u8 *Battle_GetContext(void);
extern s32 func_02089508(void);
static inline BOOL chk(void) { return func_02089508() == 0x10; }
extern void func_020eeebc(u8 *a, s32 b, s32 c, u8 d, s32 e, s32 f);

void BattleVisual_QueueUnitIndicatorAtPosition(s32 a, s32 b, s32 c)
{
    if (chk()) return;
    func_020eeebc(*(u8 **)(Battle_GetContext() + 0xc000 + 0x924), b, 0, a, 0, c);
}
