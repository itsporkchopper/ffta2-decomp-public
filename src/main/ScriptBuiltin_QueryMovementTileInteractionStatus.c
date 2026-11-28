#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char gScriptMovementTileInteractionQueryArgumentFormat[];
extern s32 Battle_HasMovementTileInteractionResult(void);
s32 ScriptBuiltin_QueryMovementTileInteractionStatus(void *vmContext, u32 functionId)
{
    S *s = vmContext;
    s32 a, b;
    ScriptVm_ReadArguments(s, gScriptMovementTileInteractionQueryArgumentFormat, &a, &b);
    switch (b) {
    case 0:
        s->f208 = Battle_HasMovementTileInteractionResult();
        break;
    case 1:
        s->f208 = 1;
        break;
    case 2:
        s->f208 = 1;
        break;
    }
    return 2;
}
