#include "types.h"

typedef struct { u8 pad[0xa]; u16 h; } O;
extern u8 *BattleSlot_GetArray(void);
extern O *BattleSlot_GetProperty(void *, s32);
extern u32 Unit_GetProperty(void *, s32);

static inline BOOL z6(void *o) { return Unit_GetProperty(o, 6) == 0; }
static inline BOOL t20(void *o) { return (Unit_GetProperty(o, 8) & 0x20) != 0; }
static inline BOOL t1(void *o) { return (Unit_GetProperty(o, 8) & 1) != 0; }
static inline BOOL t4(void *o) { return (Unit_GetProperty(o, 8) & 4) != 0; }

void Battle_MarkEligibleUnitsForEntryPlacement(void)
{
    u8 *p;
    O *o;
    s32 i;
    s32 a;
    s32 b;
    p = BattleSlot_GetArray();
    i = 0;
    goto cond;
body:
    {
        o = BattleSlot_GetProperty(p, 0x4a);
        if (z6(o)) goto next;
        if (t20(o)) goto next;
        a = 0;
        b = 0;
        if (!t1(o)) {
            if (!t4(o)) b = 1;
        }
        if (b) {
            if (!t20(o)) a = 1;
        }
        if (a) {
            o->h |= 0x800;
        }
    }
next:
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
}
