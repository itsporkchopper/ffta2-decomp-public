#include "types.h"

typedef struct { u8 b[0x20]; } T;
extern T data_ov013_0213d1a0[];

T *func_ov013_02133330(s32 i)
{
    return &data_ov013_0213d1a0[i];
}
