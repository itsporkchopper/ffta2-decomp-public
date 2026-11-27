#include "types.h"
extern s32 Battle_CollectFilteredDiamondTiles(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
s32 Battle_CollectRadiusSixteenDiamondTiles(s32 a, s32 b, s32 c, s32 d) {
    return Battle_CollectFilteredDiamondTiles(d, a, 0x10, 0xff0, b, c, 0, 0);
}
