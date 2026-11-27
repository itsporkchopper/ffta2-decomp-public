#include "types.h"
extern BOOL Unit_UsesMovementModeTwo(u32);
extern void UnitActor_GetTilePosition(u8 *, u8 *, u8 *);
extern BOOL Map_GetTileInfo(u8 *, u32, u32);
extern s32 Map_GetTileInfoSurfaceHeight(u8 *);
typedef struct { u8 pad[0xc]; u32 f0c; u8 pad1[0x22]; s16 f32; u8 pad2[0x40]; u32 f74; } O;
BOOL UnitActor_IsBelowFlaggedTileSurface(O *o)
{
    struct { u8 b0; u8 b1; u8 pad[2]; u8 buf[4]; u32 f8; u8 pad2[4]; } s;
    if (!Unit_UsesMovementModeTwo(o->f0c)) return 0;
    UnitActor_GetTilePosition((u8 *)o, &s.b1, &s.b0);
    if (!Map_GetTileInfo(s.buf, s.b1, s.b0)) return 0;
    if (!(s.f8 & 2)) return 0;
    if (o->f74 == 0) return 0;
    return o->f32 < (s16)Map_GetTileInfoSurfaceHeight(s.buf);
}
