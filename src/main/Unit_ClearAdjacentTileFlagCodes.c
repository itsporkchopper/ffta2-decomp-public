#include "types.h"

typedef struct { u8 pad[8]; u8 b8; } O;
extern u32 Unit_GetProperty(void *, s32);
extern void Unit_GetTilePosition(void *, u8 *, u8 *);
extern void SaveData_ClearTileFlagCode(s32, s32);

static inline BOOL z6(void *o) { return Unit_GetProperty(o, 6) == 0; }
static inline BOOL t20(void *o) { return (Unit_GetProperty(o, 8) & 0x20) != 0; }
static inline BOOL t1000(void *o) { return (Unit_GetProperty(o, 8) & 0x1000) != 0; }

void Unit_ClearAdjacentTileFlagCodes(O *a)
{
    u8 pr[2];
    s32 fl;
    if (z6(a)) return;
    fl = 0;
    if (t20(a)) {
        if (t1000(a)) fl = 1;
    }
    if (fl == 0) return;
    Unit_GetProperty(a, 1);
    Unit_GetTilePosition(a, &pr[1], &pr[0]);
    a->b8 = 0;
    SaveData_ClearTileFlagCode((u8)(pr[1] - 1), pr[0]);
    SaveData_ClearTileFlagCode((u8)(pr[1] + 1), pr[0]);
    SaveData_ClearTileFlagCode(pr[1], (u8)(pr[0] - 1));
    SaveData_ClearTileFlagCode(pr[1], (u8)(pr[0] + 1));
}
