#include "types.h"
typedef struct { u8 pad[0x47c]; u16 f; } G;
extern G *gEventScriptManagerControl;
void EventScript_SetOriginSceneId(u16 v)
{
    if (gEventScriptManagerControl != 0) gEventScriptManagerControl->f = v;
}
