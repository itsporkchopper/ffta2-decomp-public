#include "types.h"
typedef struct { s32 f0; s32 s[12]; } G;
extern G *gEventScriptManagerControl;
void EventScript_AttachThread(s32 i, s32 v)
{
    if (gEventScriptManagerControl->s[i] == -1) gEventScriptManagerControl->s[i] = v;
}
