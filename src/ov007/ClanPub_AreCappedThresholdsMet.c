#include "types.h"

extern u8 *func_020bd270(void);

BOOL ClanPub_AreCappedThresholdsMet(u16 *thresholds, s32 adjustment, s32 valueCap)
{
    s32 cappedValue;
    cappedValue = adjustment + func_020bd270()[0x25e4];
    if (cappedValue > valueCap) cappedValue = valueCap;
    if (cappedValue < thresholds[0]) return 0;
    cappedValue = adjustment + func_020bd270()[0x25e5];
    if (cappedValue > valueCap) cappedValue = valueCap;
    if (cappedValue < thresholds[1]) return 0;
    cappedValue = adjustment + func_020bd270()[0x25e6];
    if (cappedValue > valueCap) cappedValue = valueCap;
    if (cappedValue < thresholds[2]) return 0;
    cappedValue = adjustment + func_020bd270()[0x25e7];
    if (cappedValue > valueCap) cappedValue = valueCap;
    if (cappedValue < thresholds[3]) return 0;
    return 1;
}
