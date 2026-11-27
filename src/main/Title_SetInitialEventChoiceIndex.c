#include "types.h"

extern struct { u8 f0; u8 f1; } data_02132e50;

void Title_SetInitialEventChoiceIndex(u8 a)
{
    data_02132e50.f1 = a;
}
