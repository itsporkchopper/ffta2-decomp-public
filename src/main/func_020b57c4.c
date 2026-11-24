#include "types.h"

extern u8 *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty(void *r, s32 id);
extern u32 Unit_GetProperty(void *w, s32 id);

static inline BOOL isz(void *r)
{
    return Unit_GetProperty(r, 6) == 0;
}

u8 *func_020b57c4(s32 id)
{
    u8 *p = BattleSlot_GetArray();
    void *r;
    s32 i;

    if (id < 0xc0 || id > 0xd1) {
        return p;
    }
    i = 0;
    goto cond;
body:
    r = (void *)BattleSlot_GetProperty(p, 0x4a);
    if (!isz(r)) {
        if (id == Unit_GetProperty(r, 3)) {
            return p;
        }
    }
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
    return 0;
}
