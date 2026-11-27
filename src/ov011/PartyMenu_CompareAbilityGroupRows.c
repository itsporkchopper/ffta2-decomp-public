#include "types.h"
typedef struct { u32 w0; u32 w4; u32 id : 16; u32 hi : 16; } It;
extern u8 *AbilityGroup_GetData(u32);
s32 PartyMenu_CompareAbilityGroupRows(It *a, It *b) {
    u8 *ra = AbilityGroup_GetData(a->id);
    u8 *rb = AbilityGroup_GetData(b->id);
    s32 d = ra[10] - rb[10];
    if (d != 0) { return d; }
    return a->id - b->id;
}
