#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
extern s32 MapCursor_GetMode(void);
extern void MapCursor_SetMode(s32);
extern void BattleVisual_StartUnitPresentation(s32);
extern s32 BattleVisual_IsPresentationTaskIdle(void);
s32 ScriptBuiltin_RunUnitPresentationAndWait(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 r = MapCursor_GetMode();
    MapCursor_SetMode(0);
    BattleVisual_StartUnitPresentation(0);
    goto c;
b:
    (*(T **)(Battle_GetContext() + 0xc90c))->f0c(1);
c:
    if (BattleVisual_IsPresentationTaskIdle() == 0) goto b;
    MapCursor_SetMode(r);
    return 2;
}
