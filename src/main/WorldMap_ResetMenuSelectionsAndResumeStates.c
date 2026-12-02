#include "types.h"
typedef struct { u8 mainMenuChoiceIndex, b, c, d; } F;
extern F gWorldMapMainMenuChoiceIndexStorage;
void WorldMap_ResetMenuSelectionsAndResumeStates(void)
{
    gWorldMapMainMenuChoiceIndexStorage.mainMenuChoiceIndex = 0;
    gWorldMapMainMenuChoiceIndexStorage.d = 0;
    gWorldMapMainMenuChoiceIndexStorage.c = 0;
    gWorldMapMainMenuChoiceIndexStorage.b = 0;
}
