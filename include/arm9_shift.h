#ifndef ARM9_SHIFT_H
#define ARM9_SHIFT_H

#include "types.h"

/* ARM9 register shifts use the low byte and yield zero for counts 32 through 255. */
#ifdef __MWERKS__
#define Arm9_Lsl(value, count) ((value) << (count))
#else
static inline u32 Arm9_Lsl(u32 value, u32 count)
{
    u32 shift = (u8)count;
    return shift < 32 ? value << shift : 0;
}
#endif

#define Arm9_LslOne(count) Arm9_Lsl(1u, count)

#endif
