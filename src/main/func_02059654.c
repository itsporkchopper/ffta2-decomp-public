#include "types.h"
typedef struct { u8 p[0x2c]; u32 f2c; } A;
BOOL func_02059654(A *a) { return (a->f2c & 1) != 0; }
