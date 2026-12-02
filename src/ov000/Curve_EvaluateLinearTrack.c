#include "types.h"
#pragma opt_loop_invariants off

#include "efx_node.h"
extern s32 FX_ModS32(s32, s32);
extern s32 FX_DivS32(s32, s32);

s32 Curve_EvaluateLinearTrack(EfxCurve *curve, s32 x, s32 trackSelector) {
    EfxCurveKey *keys;
    s32 prevX, prevY, i, curX, curY;
    s32 wrapLimit;
    if (trackSelector == 0) keys = curve->tables[0]; else keys = curve->tables[1];
    wrapLimit = curve->loopLengths[trackSelector];
    if (wrapLimit != 0 && x > wrapLimit) {
        x = FX_ModS32(x, wrapLimit);
    }
    i = curY = 0;
    goto cond;
body:
    curX = keys->key;
    curY = keys->value;
    keys++;
    if (curX == x) return curY;
    if (curX > x) {
        curX = curX - prevX;
        return prevY + FX_DivS32((curY - prevY) * (x - prevX), curX);
    }
    prevX = curX;
    prevY = curY;
    i++;
cond:
    if (i < ((volatile EfxCurve *)curve)->keyCounts[trackSelector]) goto body;
    return curY;
}
