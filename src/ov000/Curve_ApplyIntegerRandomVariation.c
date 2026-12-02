#include "types.h"
#include "efx_node.h"
extern s32 Rand_NextBelowForEffects(s32);

s32 Curve_ApplyIntegerRandomVariation(EfxCurve *channel, s32 base, s32 limit)
{
    s32 limitDelta;
    if (limit != 0) {
        switch (channel->variationMode) {
        case 0:
            return base;
        case 1:
            return base + Rand_NextBelowForEffects(limit);
        case 2:
            return base - Rand_NextBelowForEffects(limit);
        case 3:
            return base + Rand_NextBelowForEffects(limit * 2) - limit;
        case 4:
            return base * Rand_NextBelowForEffects(limit) + base;
        case 5:
        L5:
            limitDelta = limit - base;
            if (limitDelta == 0) {
                return base;
            }
            return base + Rand_NextBelowForEffects(limitDelta);
        }
    } else {
        switch (channel->variationMode) {
        case 4:
            return base;
        case 5:
            goto L5;
        }
    }
    return base;
}
