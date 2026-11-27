#include "types.h"

typedef struct S { u32 pad[5]; u32 pos; u32 idx; u8 a[0x10 * 3]; u8 b[0x10 * 3]; u8 c[0x10 * 3]; u32 r0, r1, r2; } S;
extern s32 Curve_EvaluateChannel(void *a, u32 b);
extern s32 MenuGraphics_AreKeyedVisualPhaseCurvesComplete(void *s);

void MenuGraphics_StepKeyedVisualCurves(u8 *s)
{
    *(s32 *)(s + 0xac) = Curve_EvaluateChannel(s + 0x1c + *(s32 *)(s + 0x18) * 16, *(u32 *)(s + 0x14));
    *(s32 *)(s + 0xb0) = Curve_EvaluateChannel(s + 0x4c + *(s32 *)(s + 0x18) * 16, *(u32 *)(s + 0x14));
    *(s32 *)(s + 0xb4) = Curve_EvaluateChannel(s + 0x7c + *(s32 *)(s + 0x18) * 16, *(u32 *)(s + 0x14));
    *(s32 *)(s + 0x14) += 2;
    if (*(s32 *)(s + 0x18) != 1) return;
    if (MenuGraphics_AreKeyedVisualPhaseCurvesComplete(s) != 0) *(s32 *)(s + 0x14) = 0;
}
