#include "types.h"
typedef struct { u8 pad[0xa]; u16 h; } O;
extern u8 *SaveData_GetSecondaryBlockThunk(void);
extern u32 Unit_GetProperty(O *o, u32 m);
static inline BOOL z(O *o) {
    return Unit_GetProperty(o, 6) == 0;
}
static inline BOOL has(O *o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}
void Unit_AppendIndexToSavedByteList(O *o) {
    s32 i;
    s32 slot;
    u8 *p;
    p = SaveData_GetSecondaryBlockThunk() + 0x15d0;
    slot = -1;
    if (z(o)) return;
    if (has(o, 0x100)) return;
    o->h |= 0x100;
    i = 0;
    goto cond;
body:
    if (p[i] == 0) {
        slot = i;
        goto done;
    }
    i++;
cond:
    if (i < 8) goto body;
done:
    if (slot < 0) return;
    p[slot] = Unit_GetProperty(o, 2) + 1;
}
