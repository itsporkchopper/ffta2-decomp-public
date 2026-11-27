#include "types.h"
typedef struct { u8 a, b, c, d; } F;
extern F data_0213143c;
void WorldMap_ResetMenuResumeStates(void)
{
    data_0213143c.c = 0;
    data_0213143c.b = 0;
}
