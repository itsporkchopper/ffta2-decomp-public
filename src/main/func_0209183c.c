#include "types.h"
typedef struct { u32 a0; u32 a1; u32 a2; void *f0c; } S;
extern S gEventScriptState;
extern void *func_02042798(u32 n);
void func_0209183c(void)
{
    if (gEventScriptState.f0c != 0) return;
    gEventScriptState.f0c = func_02042798(0x8000);
}
