#include "types.h"

extern u32 Rand_NextU32(s32 x);
extern s32 Unit_GetProperty(s32 unit, s32 n);
extern s32 Unit_GetDataProperty(s32 unit, s32 n);

s32 Unit_CalculateGrowthProperty(s32 unit, s32 sel, s32 initialDataProperty, s32 growthDataProperty, s32 minimumValue, s32 maximumValue)
{
    s32 base;
    s32 scaledIncrement;
    u32 randomStep;
    s32 lvl;
    s32 threshold;
    s32 v;
    s32 t;

    randomStep = Rand_NextU32(0) % 3;
    base = Unit_GetProperty(unit, sel);
    scaledIncrement = Unit_GetDataProperty(unit, initialDataProperty) * 10;
    lvl = Unit_GetProperty(unit, 0xe);
    if (sel == 0x11) {
        if (lvl == 1) {
            threshold = 100;
        } else {
            threshold = Unit_GetDataProperty(unit, growthDataProperty);
        }
        if (Rand_NextU32(0) % 100 < threshold) {
            if (lvl > 1) {
                scaledIncrement = 10;
            }
            base += scaledIncrement / 10;
        }
    } else {
        if (lvl == 1) {
            v = 0;
        } else {
            v = Unit_GetDataProperty(unit, growthDataProperty);
        }
        t = v * 10;
        if (randomStep == 0) {
            if (v % 10 != 0) {
                v += 10;
            }
            t += v;
        } else if (randomStep == 1) {
            t -= v;
        }
        if (lvl > 1) {
            scaledIncrement = 0;
        }
        scaledIncrement += t;
        base += scaledIncrement / 10;
    }
    if (base > maximumValue) {
        base = maximumValue;
    }
    if (base < minimumValue) {
        base = minimumValue;
    }
    return base;
}
