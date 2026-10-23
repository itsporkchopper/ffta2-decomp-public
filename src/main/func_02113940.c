#include "types.h"
typedef struct { u32 pad : 8; u32 f : 1; } B;
extern B *func_020bca7c(void);
u32 func_02113940(void)
{
    return func_020bca7c()->f;
}
