#include "types.h"
extern void func_02041e10(void);
extern s32 func_02041d78(u32 a, u32 b);
s32 func_02041e44(s32 n, s32 f) { if (n == -1) { return -1; } if (f != 0) { func_02041e10(); } return func_02041d78(0, n); }
