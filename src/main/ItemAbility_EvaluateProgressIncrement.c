#include "types.h"
typedef struct { u8 *progressStorage; u8 pad[6]; u8 progressLimit; u8 progressByte; } AbilityProgressRowView;
BOOL ItemAbility_EvaluateProgressIncrement(AbilityProgressRowView *row, u32 progressIncrement, s32 testOnly) {
    u32 updatedProgressByte;
    u32 lim;
    if (row->progressByte & 0x80) return 0;
    lim = row->progressLimit;
    updatedProgressByte = (u8)(row->progressByte + progressIncrement);
    if (updatedProgressByte >= lim) updatedProgressByte = (u8)(lim | 0x80);
    if (testOnly == 0) {
        if (row->progressStorage != 0) *row->progressStorage = updatedProgressByte;
        row->progressByte = updatedProgressByte;
    }
    return (updatedProgressByte & 0x80) != 0;
}
