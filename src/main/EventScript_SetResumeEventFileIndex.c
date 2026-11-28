#include "types.h"

extern u16 gEventScriptResumeEventFileIndex;

void EventScript_SetResumeEventFileIndex(u16 resumeEventFileIndex)
{
    gEventScriptResumeEventFileIndex = resumeEventFileIndex;
}
