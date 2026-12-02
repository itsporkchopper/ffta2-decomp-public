#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off

#include "efx_node.h"

extern s32 Curve_EvaluateLinearTrack(EfxCurve *, s32, s32);
extern s32 Curve_ApplyIntegerRandomVariation(EfxCurve *, s32, s32);
extern s32 Curve_ApplyIntegerSampledVariation(EfxCurve *, s32, s32, s32);
extern s32 Curve_EvaluateLinearIntegerChannel(EfxCurve *, s32);
extern s32 Rand_NextBelowForEffects(s32);

#define G0(o, v) \
    if ((o)->keyCounts[0] == 0) { \
        v = 0; \
    } else if ((o)->keyCounts[0] == 1) { \
        v = (o)->tables[0][0].value; \
    } else { \
        v = Curve_EvaluateLinearTrack((o), x, 0); \
    }
#define G1(o, v) \
    if ((o)->keyCounts[1] == 0) { \
        v = 0; \
    } else if ((o)->keyCounts[1] == 1) { \
        v = (o)->tables[1][0].value; \
    } else { \
        v = Curve_EvaluateLinearTrack((o), x, 1); \
    }

u32 Curve_EvaluateColorChannels(EfxCurveColor *colorCurveGroup, s32 x)
{
    EfxElementRgba out;
    s32 green, red, r6, variationLimit, sharedVariationSample, alpha;
    if (colorCurveGroup->shareBase || colorCurveGroup->shareVariation) {
        if (colorCurveGroup->shareBase && colorCurveGroup->shareVariation) {
            G0(&colorCurveGroup->channels[0], r6)
            G1(&colorCurveGroup->channels[0], variationLimit)
            r6 = Curve_ApplyIntegerRandomVariation(&colorCurveGroup->channels[0], r6, variationLimit);
            green = r6;
            red = r6;
        } else if (colorCurveGroup->shareBase) {
            G0(&colorCurveGroup->channels[0], r6)
            G1(&colorCurveGroup->channels[0], variationLimit)
            red = Curve_ApplyIntegerRandomVariation(&colorCurveGroup->channels[0], r6, variationLimit);
            G1(&colorCurveGroup->channels[1], variationLimit)
            green = Curve_ApplyIntegerRandomVariation(&colorCurveGroup->channels[1], r6, variationLimit);
            G1(&colorCurveGroup->channels[2], variationLimit)
            r6 = Curve_ApplyIntegerRandomVariation(&colorCurveGroup->channels[2], r6, variationLimit);
        } else {
            G1(&colorCurveGroup->channels[0], variationLimit)
            if (variationLimit == 0) sharedVariationSample = 0; else sharedVariationSample = Rand_NextBelowForEffects(variationLimit);
            G0(&colorCurveGroup->channels[0], r6)
            red = Curve_ApplyIntegerSampledVariation(&colorCurveGroup->channels[0], r6, variationLimit, sharedVariationSample);
            G0(&colorCurveGroup->channels[1], r6)
            green = Curve_ApplyIntegerSampledVariation(&colorCurveGroup->channels[0], r6, variationLimit, sharedVariationSample);
            G0(&colorCurveGroup->channels[2], r6)
            r6 = Curve_ApplyIntegerSampledVariation(&colorCurveGroup->channels[0], r6, variationLimit, sharedVariationSample);
        }
        alpha = Curve_EvaluateLinearIntegerChannel(&colorCurveGroup->channels[3], x);
    } else {
        red = Curve_EvaluateLinearIntegerChannel(&colorCurveGroup->channels[0], x);
        green = Curve_EvaluateLinearIntegerChannel(&colorCurveGroup->channels[1], x);
        r6 = Curve_EvaluateLinearIntegerChannel(&colorCurveGroup->channels[2], x);
        alpha = Curve_EvaluateLinearIntegerChannel(&colorCurveGroup->channels[3], x);
    }
    if (red > 0x1f) red = 0x1f;
    if (green > 0x1f) green = 0x1f;
    if (r6 > 0x1f) r6 = 0x1f;
    if (alpha > 0x1f) alpha = 0x1f;
    out.channels[0] = red;
    out.channels[1] = green;
    out.channels[2] = r6;
    out.channels[3] = alpha;
    return out.rgba;
}
