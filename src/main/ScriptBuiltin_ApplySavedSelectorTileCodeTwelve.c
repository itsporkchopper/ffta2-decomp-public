#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 Battle_ApplySavedSelectorTileCodeTwelve(void);
s32 ScriptBuiltin_ApplySavedSelectorTileCodeTwelve(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    vmView->f208 = Battle_ApplySavedSelectorTileCodeTwelve();
    return 2;
}
