#include "types.h"
extern void EventScript_SetSavedEventFileIndex(u16 eventFileIndex);
void EventScript_SetSavedEventFileIndexThunk(u16 eventFileIndex) { EventScript_SetSavedEventFileIndex(eventFileIndex); }
