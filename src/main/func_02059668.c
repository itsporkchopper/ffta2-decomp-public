#include "types.h"
typedef struct { u8 p[0xda]; u16 fda; } A;
BOOL func_02059668(A *a) { return (a->fda & 0x4000) != 0; }
