#include "types.h"
typedef struct { u8 pad[0xc]; u8 b0c; } O;
extern s32 func_02091458(u32);
static inline s32 f2(O *o, u32 v) { if (func_02091458(v) != 0) return 0x11; o->b0c = 0; return 0x10; }
s32 func_0209cb3c(O *o, u8 *p)
{
  if (func_02091458(o->b0c = p[2]) == 0) { o->b0c = 0; return 0x10; } return 0x11;
}
