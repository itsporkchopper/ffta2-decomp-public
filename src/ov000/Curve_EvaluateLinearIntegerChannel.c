#include "types.h"
#include "efx_node.h"
extern s32 Curve_EvaluateLinearTrack(EfxCurve *, s32, s32);
extern s32 Curve_ApplyIntegerRandomVariation(EfxCurve *, s32, s32);

s32 Curve_EvaluateLinearIntegerChannel(EfxCurve *channel, s32 x)
{
    s32 baseValue;
    s32 variationLimit;
    if (channel->keyCounts[0] == 0) {
        baseValue = 0;
    } else if (channel->keyCounts[0] == 1) {
        baseValue = channel->tables[0][0].value;
    } else {
        baseValue = Curve_EvaluateLinearTrack(channel, x, 0);
    }
    if (channel->keyCounts[1] == 0) {
        return baseValue;
    }
    if (channel->keyCounts[1] == 1) {
        variationLimit = channel->tables[1][0].value;
    } else {
        variationLimit = Curve_EvaluateLinearTrack(channel, x, 1);
    }
    return Curve_ApplyIntegerRandomVariation(channel, baseValue, variationLimit);
}
