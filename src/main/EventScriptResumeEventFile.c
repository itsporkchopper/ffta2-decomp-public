#include "event_script_scene_state.h"

u16 EventScript_GetResumeEventFileIndex(void)
{
    return gEventScriptResumeEventFileIndex;
}

void EventScript_SetResumeEventFileIndex(u16 resumeEventFileIndex)
{
    gEventScriptResumeEventFileIndex = resumeEventFileIndex;
}
