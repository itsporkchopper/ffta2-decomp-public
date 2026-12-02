#include "types.h"

extern s32 Unit_IsChocoboKnight(void *r);
extern s32 Unit_IsAdjacentChocoboTargetAllowed(s32, s32);

s32 Unit_IsChocoboKnightWithAdjacentChocoboTarget(s32 unit)
{
    s32 isChocoboKnight = Unit_IsChocoboKnight(unit);
    if (isChocoboKnight == 0) return isChocoboKnight;
    if (Unit_IsAdjacentChocoboTargetAllowed(unit, 1)) return 1;
    if (Unit_IsAdjacentChocoboTargetAllowed(unit, 2)) return 1;
    if (Unit_IsAdjacentChocoboTargetAllowed(unit, 3)) return 1;
    if (Unit_IsAdjacentChocoboTargetAllowed(unit, 0)) return 1;
    return 0;
}
