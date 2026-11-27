#include "types.h"
typedef struct { u8 pad[0x9db4]; s32 f9db4; } G;
extern G *Battle_GetContext(void);
void Battle_SetSpriteDepthOffset(s32 a)
{
    Battle_GetContext()->f9db4 = a;
}
