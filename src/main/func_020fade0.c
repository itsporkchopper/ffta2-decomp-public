#include "types.h"
typedef struct { u8 p[0x1e0]; void *f1e0; } O;
extern s32 func_02041624(void *);
s32 func_020fade0(O *o) { return func_02041624(o->f1e0); }
