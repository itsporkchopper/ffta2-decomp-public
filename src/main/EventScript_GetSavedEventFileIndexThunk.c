#include "types.h"
extern u16 EventScript_GetSavedEventFileIndex(void);
u16 EventScript_GetSavedEventFileIndexThunk(void) { return EventScript_GetSavedEventFileIndex(); }
