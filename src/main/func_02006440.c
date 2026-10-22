#include "types.h"

typedef struct { u32 w[8]; } B32;

void func_02006440(B32 *src, B32 *dst)
{
    dst[0] = src[0];
    dst[0] = src[1];
}
