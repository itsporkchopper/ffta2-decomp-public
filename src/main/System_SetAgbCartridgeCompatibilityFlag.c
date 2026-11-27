#include "types.h"

typedef struct { s8 a, b, c, d, e; } G;
extern G data_021325e4;

void System_SetAgbCartridgeCompatibilityFlag(s32 v)
{
    data_021325e4.a = v;
}
