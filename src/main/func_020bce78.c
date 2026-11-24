#include "types.h"
typedef struct { u32 idx : 8; } S;
extern S *func_020bca7c(void);
extern u8 *func_020bca94(void);
extern u32 BattleSlot_GetProperty(u8 *o, u32 k);
u32 func_020bce78(void) {
    S *a = func_020bca7c();
    return BattleSlot_GetProperty(func_020bca94() + a->idx * 0x48, 0x4a);
}
