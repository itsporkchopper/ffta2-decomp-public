#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0xc90c]; Vt *vt; u8 pad2[0x30]; u8 *f940; } G;
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern G *Battle_GetContext(void);
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void Mem_Free(void *);
extern void *Mem_AllocHeap6OrHeap5Tail(s32);
extern void MI_CpuFill8(void *, s32, s32);
s32 ScriptBuiltin_InitializeEntrySlotWorkBuffer(void *vmContext, u32 functionId)
{
    if (Battle_GetContext()->f940 != 0) Mem_Free(Battle_GetContext()->f940);
    Battle_GetContext()->f940 = Mem_AllocHeap6OrHeap5Tail(0x38);
    MI_CpuFill8(Battle_GetContext()->f940, 0, 0x38);
    return 2;
}
