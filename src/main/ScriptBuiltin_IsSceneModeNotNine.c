#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 EventScript_GetSceneMode(void);
s32 ScriptBuiltin_IsSceneModeNotNine(S *self)
{
    self->f208 = EventScript_GetSceneMode() != 9;
    return 2;
}
