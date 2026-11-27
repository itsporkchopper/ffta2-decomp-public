#include "types.h"

typedef struct { u32 lo : 16; u32 hi : 16; } H;
extern H *func_020bca7c(void);

void EventScript_SetSavedSceneResourceEntryId(u16 v)
{
    func_020bca7c()->hi = v;
}
