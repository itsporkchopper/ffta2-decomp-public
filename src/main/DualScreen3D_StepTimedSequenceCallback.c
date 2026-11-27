#include "types.h"
extern struct {
    u32 f0;
    u32 f4;
    u8 *f8;
    u32 fc;
    s32 (*f10)(u32, u32, u32, u32);
    u32 f14;
} gDualScreen3DSequenceRequestState;
extern void Sound_PlayBattleEffect(void);
BOOL DualScreen3D_StepTimedSequenceCallback(void)
{
    u32 n, m;
    s32 r;
    s32 (*cb)(u32, u32, u32, u32) = gDualScreen3DSequenceRequestState.f10;
    if (cb != 0) {
        n = gDualScreen3DSequenceRequestState.f0;
        gDualScreen3DSequenceRequestState.f0 = n + 1;
        if (n % 15 == 0) {
            m = gDualScreen3DSequenceRequestState.f4 + 1;
            gDualScreen3DSequenceRequestState.f4 = m;
            if (m == gDualScreen3DSequenceRequestState.fc) {
                r = cb(gDualScreen3DSequenceRequestState.f14, (gDualScreen3DSequenceRequestState.f8 + gDualScreen3DSequenceRequestState.fc)[-1], 0, gDualScreen3DSequenceRequestState.fc - 1);
                if (r > 0) Sound_PlayBattleEffect();
                return 0;
            }
            r = cb(gDualScreen3DSequenceRequestState.f14, (gDualScreen3DSequenceRequestState.f8 + m)[-1], gDualScreen3DSequenceRequestState.f8[m], m - 1);
            if (r > 0) Sound_PlayBattleEffect();
        }
        goto ret1;
    }
    return 0;
ret1:
    return 1;
}
