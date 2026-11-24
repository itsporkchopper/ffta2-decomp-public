#include "types.h"
typedef struct { u8 p0[0xb]; u8 b; u8 p1[3]; u8 f; u8 p2[0x10]; u32 pad8:8; u32 b8:1; u32 pad9:15; u32 b24:1; u32 b25:1; u32 b26:1; u32 b27:1; u32 b28:4; } S;
extern S *AbilityData_GetRecord(void);

extern s32 func_02045cc4(s32 a);
BOOL func_02046ec4(s32 a) { S *s = AbilityData_GetRecord(); if (func_02045cc4(a) != 0) return 0; return s->b == 0; }
