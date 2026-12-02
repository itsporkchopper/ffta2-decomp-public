#include "types.h"
#pragma opt_lifetimes off

#include "efx_node.h"
extern s32 Curve_EvaluateTrack(EfxCurve *, s32, s32);
extern s32 Curve_ApplyRandomVariation(EfxCurve *, s32, s32);
extern s32 Curve_ApplySampledVariation(EfxCurve *, s32, s32, s32);
extern s32 Curve_EvaluateChannel(EfxCurve *, s32);
extern s32 Rand_NextBelow(s32);

EfxElementVec4 Curve_EvaluateVector(EfxCurveVector *vectorCurveGroup, s32 arg)
{
    EfxElementVec4 vectorSample;
    s32 a, variationLimit, sharedVariationSample;

    if (vectorCurveGroup->valueMode == 0) {
        vectorSample.x = vectorSample.y = vectorSample.z = 0;
        return vectorSample;
    }
    if (vectorCurveGroup->valueMode == 1) {
        vectorSample.x = vectorSample.y = vectorSample.z = 0x1000;
        return vectorSample;
    }
    if (vectorCurveGroup->shareBase != 0 || vectorCurveGroup->shareVariation != 0) {
        if (vectorCurveGroup->shareBase != 0 && vectorCurveGroup->shareVariation != 0 && vectorCurveGroup->baseGrouping == 0 && vectorCurveGroup->variationGrouping == 0) {
            a = Curve_EvaluateTrack(&vectorCurveGroup->components[0], arg, 0);
            variationLimit = Curve_EvaluateTrack(&vectorCurveGroup->components[0], arg, 1);
            vectorSample.x = vectorSample.y = vectorSample.z = Curve_ApplyRandomVariation(&vectorCurveGroup->components[0], a, variationLimit);
            goto done;
        }
        if (vectorCurveGroup->shareBase != 0) {
            switch (vectorCurveGroup->baseGrouping) {
            case 0:
                vectorSample.x = vectorSample.y = vectorSample.z = Curve_EvaluateTrack(&vectorCurveGroup->components[0], arg, 0);
                break;
            case 1:
                vectorSample.x = vectorSample.y = Curve_EvaluateTrack(&vectorCurveGroup->components[0], arg, 0);
                vectorSample.z = Curve_EvaluateTrack(&vectorCurveGroup->components[2], arg, 0);
                break;
            case 2:
                vectorSample.x = vectorSample.z = Curve_EvaluateTrack(&vectorCurveGroup->components[0], arg, 0);
                vectorSample.y = Curve_EvaluateTrack(&vectorCurveGroup->components[1], arg, 0);
                break;
            case 3:
                vectorSample.y = vectorSample.z = Curve_EvaluateTrack(&vectorCurveGroup->components[1], arg, 0);
                vectorSample.x = Curve_EvaluateTrack(&vectorCurveGroup->components[0], arg, 0);
                break;
            }
        } else {
            vectorSample.x = Curve_EvaluateTrack(&vectorCurveGroup->components[0], arg, 0);
            vectorSample.y = Curve_EvaluateTrack(&vectorCurveGroup->components[1], arg, 0);
            vectorSample.z = Curve_EvaluateTrack(&vectorCurveGroup->components[2], arg, 0);
        }
        if (vectorCurveGroup->shareVariation != 0) {
            switch (vectorCurveGroup->variationGrouping) {
            case 0:
                a = Curve_EvaluateTrack(&vectorCurveGroup->components[0], arg, 1);
                if (a == 0) arg = 0; else arg = Rand_NextBelow(a);
                vectorSample.x = Curve_ApplySampledVariation(&vectorCurveGroup->components[0], vectorSample.x, a, arg);
                vectorSample.y = Curve_ApplySampledVariation(&vectorCurveGroup->components[0], vectorSample.y, a, arg);
                vectorSample.z = Curve_ApplySampledVariation(&vectorCurveGroup->components[0], vectorSample.z, a, arg);
                break;
            case 1:
                a = Curve_EvaluateTrack(&vectorCurveGroup->components[0], arg, 1);
                if (a == 0) sharedVariationSample = 0; else sharedVariationSample = Rand_NextBelow(a);
                vectorSample.x = Curve_ApplySampledVariation(&vectorCurveGroup->components[0], vectorSample.x, a, sharedVariationSample);
                vectorSample.y = Curve_ApplySampledVariation(&vectorCurveGroup->components[0], vectorSample.y, a, sharedVariationSample);
                a = Curve_EvaluateTrack(&vectorCurveGroup->components[2], arg, 1);
                if (a != 0) a = Rand_NextBelow(a);
                vectorSample.z = Curve_ApplyRandomVariation(&vectorCurveGroup->components[2], vectorSample.z, a);
                break;
            case 2:
                a = Curve_EvaluateTrack(&vectorCurveGroup->components[0], arg, 1);
                if (a == 0) sharedVariationSample = 0; else sharedVariationSample = Rand_NextBelow(a);
                vectorSample.x = Curve_ApplySampledVariation(&vectorCurveGroup->components[0], vectorSample.x, a, sharedVariationSample);
                vectorSample.z = Curve_ApplySampledVariation(&vectorCurveGroup->components[0], vectorSample.z, a, sharedVariationSample);
                a = Curve_EvaluateTrack(&vectorCurveGroup->components[1], arg, 1);
                if (a != 0) a = Rand_NextBelow(a);
                vectorSample.y = Curve_ApplyRandomVariation(&vectorCurveGroup->components[1], vectorSample.y, a);
                break;
            case 3:
                a = Curve_EvaluateTrack(&vectorCurveGroup->components[1], arg, 1);
                if (a == 0) sharedVariationSample = 0; else sharedVariationSample = Rand_NextBelow(a);
                vectorSample.y = Curve_ApplySampledVariation(&vectorCurveGroup->components[1], vectorSample.y, a, sharedVariationSample);
                vectorSample.z = Curve_ApplySampledVariation(&vectorCurveGroup->components[1], vectorSample.z, a, sharedVariationSample);
                a = Curve_EvaluateTrack(&vectorCurveGroup->components[0], arg, 1);
                if (a != 0) a = Rand_NextBelow(a);
                vectorSample.x = Curve_ApplyRandomVariation(&vectorCurveGroup->components[0], vectorSample.x, a);
                break;
            }
        } else {
            vectorSample.x = Curve_ApplyRandomVariation(&vectorCurveGroup->components[0], vectorSample.x, Curve_EvaluateTrack(&vectorCurveGroup->components[0], arg, 1));
            vectorSample.y = Curve_ApplyRandomVariation(&vectorCurveGroup->components[1], vectorSample.y, Curve_EvaluateTrack(&vectorCurveGroup->components[1], arg, 1));
            vectorSample.z = Curve_ApplyRandomVariation(&vectorCurveGroup->components[2], vectorSample.z, Curve_EvaluateTrack(&vectorCurveGroup->components[2], arg, 1));
        }
    done:;
    } else {
        vectorSample.x = Curve_EvaluateChannel(&vectorCurveGroup->components[0], arg);
        vectorSample.y = Curve_EvaluateChannel(&vectorCurveGroup->components[1], arg);
        vectorSample.z = Curve_EvaluateChannel(&vectorCurveGroup->components[2], arg);
    }
    return vectorSample;
}
