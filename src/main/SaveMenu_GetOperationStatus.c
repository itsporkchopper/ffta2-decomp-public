#include "types.h"

typedef struct { s8 a, b, c, d, e; } G;
extern G data_021325e4;

s32 SaveMenu_GetOperationStatus(void)
{
    return data_021325e4.c;
}
