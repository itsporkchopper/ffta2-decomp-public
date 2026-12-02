/* The ARM9's divider and square root units (0x04000280-0x040002bf), as the
 * game reaches them through khdays_io_load/store: results are ready at once
 * (the busy bit never set). Behaviour per GBATEK "DS Maths". */
#include <string.h>

#include "io_math.h"

static unsigned char regs[0x40]; /* 0x04000280.. */

#define R16(o) (*(unsigned short *)(regs + (o)))
#define R32(o) (*(unsigned int *)(regs + (o)))
#define R64(o) (*(long long *)(regs + (o)))

static void divide(void)
{
    int mode = R16(0x00) & 3;
    long long num = mode == 0 ? (long long)(int)R32(0x10) : R64(0x10);
    long long den = mode == 1 || mode == 0 ? (long long)(int)R32(0x18) : R64(0x18);
    unsigned short cnt = R16(0x00) & ~0x4000;
    if (((mode == 0 || mode == 1) ? (int)R32(0x18) == 0 : R64(0x18) == 0))
        cnt |= 0x4000;
    R16(0x00) = cnt;
    if (den == 0) {
        R64(0x20) = num < 0 ? 1 : -1;
        if (mode == 0)
            R64(0x20) ^= 0xffffffff00000000ll;
        R64(0x28) = num;
        return;
    }
    if (num == (long long)0x8000000000000000ull && den == -1) {
        R64(0x20) = num;
        R64(0x28) = 0;
        return;
    }
    R64(0x20) = num / den;
    R64(0x28) = num % den;
}

static void square_root(void)
{
    unsigned long long v = (R16(0x30) & 1) ? (unsigned long long)R64(0x38) : R32(0x38);
    unsigned long long r = 0, bit = 1ull << 62;
    while (bit > v)
        bit >>= 2;
    while (bit) {
        if (v >= r + bit) {
            v -= r + bit;
            r = (r >> 1) + bit;
        } else
            r >>= 1;
        bit >>= 2;
    }
    R32(0x34) = (unsigned int)r;
}

int io_math_owns(khdays_ref a)
{
    return a >= 0x04000280u && a < 0x040002c0u;
}

unsigned int io_math_load(khdays_ref a, unsigned int size)
{
    unsigned int v = 0;
    memcpy(&v, regs + (a - 0x04000280u), size);
    return v;
}

void io_math_store(khdays_ref a, unsigned int size, unsigned int value)
{
    unsigned int o = a - 0x04000280u;
    memcpy(regs + o, &value, size);
    if (o < 0x20)
        divide();
    else if (o >= 0x30 && o < 0x40 && o != 0x34)
        square_root();
}
