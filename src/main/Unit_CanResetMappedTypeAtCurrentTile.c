#include "types.h"

extern s32 func_020b5110(s32);
extern void Unit_GetTilePosition(s32, u8 *, u8 *);
extern s32 Map_IsTileCellValid(u8, u8);
extern u32 Map_GetMaskedTileFlags(u8, u8);
extern s32 Unit_CalculateDerivedProperty(s32, s32, s32);

typedef struct { u8 y, x; } XY;

s32 Unit_CanResetMappedTypeAtCurrentTile(s32 a)
{
    XY p;
    u32 r, m;
    if (func_020b5110(a) != 0) {
        Unit_GetTilePosition(a, &p.x, &p.y);
        if (Map_IsTileCellValid(p.x, p.y) == 0) return 0;
        r = Map_GetMaskedTileFlags(p.x, p.y);
        m = r & 2;
        if (m != 0 || (r & 0x200) != 0) {
            if (m != 0) {
                if (Unit_CalculateDerivedProperty(a, 0, 0x5c) == 3) return 1;
            }
            return 0;
        }
        return 1;
    }
    return 0;
}
