#include "types.h"
typedef struct { u8 pad[0x9db4]; s32 f9db4; } G;
extern G *func_020672ec(void);
void func_0206d518(s32 a)
{
    func_020672ec()->f9db4 = a;
}
