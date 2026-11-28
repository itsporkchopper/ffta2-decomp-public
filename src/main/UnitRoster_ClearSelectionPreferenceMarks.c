#include "types.h"
typedef struct { u8 pad[0xa]; u16 h : 1; u16 b1 : 1; } O;
extern O *UnitRoster_GetArray(void);
extern u32 Unit_GetProperty(O *o, u32 m);
static inline BOOL z(O *o) {
    return Unit_GetProperty(o, 6) == 0;
}
static inline BOOL has(O *o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}
void UnitRoster_ClearSelectionPreferenceMarks(void) {
    O *o = UnitRoster_GetArray();
    s32 i = 0;
    goto cond;
body:
    if (z(o)) goto next;
    if (!has(o, 0x200)) o->b1 = 0;
next:
    i++;
    o = (O *)((u8 *)o + 0x11c);
cond:
    if (i < 0x18) goto body;
}
