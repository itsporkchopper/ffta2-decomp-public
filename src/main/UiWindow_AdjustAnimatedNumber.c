#include "types.h"
extern u32 UiWindow_ReadNumericWindowSourceValue(u8 *);
extern void UiWindow_PlayNumericAdjustmentSound(u8 *);
extern void LineStepper_InitYMajor(void *, u32, u32, u32, u32);
void UiWindow_AdjustAnimatedNumber(u8 *o, s32 d, s32 e) {
    s32 f = 0;
    u32 cur, lim, t;
    if (o == 0) return;
    if (*(s32 *)(o + 0xbc) > 0) cur = *(u32 *)(o + 0x9c);
    else cur = UiWindow_ReadNumericWindowSourceValue(o);
    lim = (*(s32 *)(o + 0x84) == 2) ? 9999 : 99999999;
    if (cur >= lim && d > 0) f = 1;
    else if (cur == 0 && d < 0) f = 1;
    if (f) {
        if (e == 0) UiWindow_PlayNumericAdjustmentSound(o);
        return;
    }
    t = cur + d;
    if (t > lim) t = lim;
    else if ((s32)t < 0) t = 0;
    d = t - cur;
    if (d < 0) d = -d;
    if (d >= 20) d = 20;
    LineStepper_InitYMajor(o + 0x94, cur, 0, t, d);
}
