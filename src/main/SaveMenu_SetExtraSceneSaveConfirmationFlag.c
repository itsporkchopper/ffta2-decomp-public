#include "types.h"

typedef struct { s8 a, b, c, d, e; } G;
extern G data_021325e4;

void SaveMenu_SetExtraSceneSaveConfirmationFlag(s32 v)
{
    data_021325e4.e = v;
}
