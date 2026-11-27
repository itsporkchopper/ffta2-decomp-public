#include "types.h"
typedef struct { s32 f[8]; u16 h20; } G;
extern G gEventResources;
void EventScript_SetSceneResourceEntryId(u16 a)
{
    gEventResources.h20 = a;
}
