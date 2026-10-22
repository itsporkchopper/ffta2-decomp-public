#include "types.h"
typedef struct { u8 pad[0x80]; s32 b0 : 1; s32 b1 : 1; s32 b2 : 1; s32 b3 : 1; s32 b4 : 1; } O;
extern void func_020b1fdc(O *);
static inline s32 chk(O *o) { return o ? o->b3 : 1; }
O *func_ov012_02134124(O *o) { if (o == 0) return 0; if (chk(o) == 0) return o; if (o != 0) func_020b1fdc(o); return 0; }
