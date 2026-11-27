#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
typedef struct { u32 pad : 8; u32 f : 1; } B;
extern B *func_020bca7c(void);
s32 ScriptBuiltin_QuerySecondarySaveBitEight(S *s)
{
    s->f208 = func_020bca7c()->f;
    return 2;
}
