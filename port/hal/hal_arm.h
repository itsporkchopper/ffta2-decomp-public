/* ARM register-operation semantics the HAL's translations of hand-written
 * assembly need where C's differ: shifts by a register amount (ARM: an
 * amount of 32 or more gives 0, or the sign for asr; C: undefined) and clz
 * (ARM: clz 0 is 32; __builtin_clz(0) is undefined). */
#ifndef PORT_HAL_ARM_H
#define PORT_HAL_ARM_H

#include "hal.h"

/* lsl/lsr/asr by a register: the low byte of the register is the amount */
static inline u32 arm_lsl(u32 v, u32 n)
{
    n &= 0xff;
    return n >= 32 ? 0 : v << n;
}
static inline u32 arm_lsr(u32 v, u32 n)
{
    n &= 0xff;
    return n >= 32 ? 0 : v >> n;
}
static inline u32 arm_asr(u32 v, u32 n)
{
    n &= 0xff;
    if (n >= 32)
        return (s32)v < 0 ? 0xffffffffu : 0;
    return (u32)((s32)v >> n);
}
static inline u32 arm_clz(u32 v) { return v ? (u32)__builtin_clz(v) : 32; }

#endif
