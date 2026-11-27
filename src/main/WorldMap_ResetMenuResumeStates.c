#include "types.h"
typedef struct { u8 a, b, c, d; } F;
extern F gWorldMapMainMenuChoiceIndexStorage;
void WorldMap_ResetMenuResumeStates(void)
{
    gWorldMapMainMenuChoiceIndexStorage.c = 0;
    gWorldMapMainMenuChoiceIndexStorage.b = 0;
}
