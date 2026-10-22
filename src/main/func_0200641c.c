#include "types.h"

typedef struct { u32 w[12]; } B48;
typedef struct { u32 a, b, c; } B12;

void func_0200641c(B12 *src, B12 *dst)
{
    dst[0] = src[0];
    dst[0] = src[1];
    dst[0] = src[2];
    dst[0] = src[3];
}
