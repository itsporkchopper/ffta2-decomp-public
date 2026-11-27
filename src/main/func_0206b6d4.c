#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 Battle_ApplySavedSelectorTileCodeTwelve(void);
s32 func_0206b6d4(S *s)
{
    s->f208 = Battle_ApplySavedSelectorTileCodeTwelve();
    return 2;
}
