#include "types.h"

typedef struct { u32 lo : 16; u32 hi : 16; } H;
extern H *func_020bca7c(void);

u16 EventScript_GetSavedSceneResourceEntryId(void)
{
    return func_020bca7c()->hi;
}
