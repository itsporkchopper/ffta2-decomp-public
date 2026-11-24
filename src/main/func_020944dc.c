#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *func_020bca94(void);
extern u32 BattleSlot_GetProperty();
extern u32 Unit_GetProperty(u32, u32);
extern void func_020642b0();
static inline BOOL z6(u32 a) { return Unit_GetProperty(a, 6) == 0; }
void func_020944dc(u32 a)
{
    u8 *p;
    u32 h;
    s32 i;
    p = func_020bca94();
    i = 0;
    goto cond;
body:
    h = BattleSlot_GetProperty(p, 0x4a);
    if (!z6(h)) func_020642b0(Battle_GetContext() + 0x1b8 + 0x9c00, h, a);
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
}
