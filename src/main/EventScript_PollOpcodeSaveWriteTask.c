#include "types.h"
extern s32 EventScript_IsSaveTaskIdle();
s32 EventScript_PollOpcodeSaveWriteTask() { return EventScript_IsSaveTaskIdle(); }
