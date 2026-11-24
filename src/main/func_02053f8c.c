#include "types.h"
extern s32 func_020847ac(void);
extern s32 Scene_GetCurrentId(void);
extern s32 func_0201f568(void);
s32 func_02053f8c(void){ s32 v = func_020847ac(); if (v == -1) { if ((Scene_GetCurrentId() == 2 && func_0201f568() == 0) || Scene_GetCurrentId() == 3) return 0; return 1; } return (u8)v; }
