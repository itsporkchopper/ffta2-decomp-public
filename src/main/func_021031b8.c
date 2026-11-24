#include "types.h"
typedef struct { u8 pad[0xc93c]; s8 b; } G;
extern void MI_CpuFill8(void *a, s32 b, s32 c);
extern G *Battle_GetContext(void);
extern void *Task_Create(s32 a, void *fn, s32 b, s32 c);
extern void func_02103064(void *);
void func_021031b8(void *a)
{
    u8 *o;
    MI_CpuFill8(a, 0, 0xf0);
    Battle_GetContext()->b++;
    o = Task_Create(6, func_02103064, 0x400, 0xa9);
    *(void **)(o + 8) = a;
}
