#include "types.h"
typedef struct { u32 f0, f4; void *f8; u32 fc; } O;
typedef struct { u8 pad[8]; O *f8; } Task;
extern u8 *Battle_GetContext(void);
extern void MI_CpuFill8(void *, u32, u32);
extern Task *Task_Create(u32, void *, u32, u32);
extern void BattleScript_LoadRuntimeTask(void);
typedef struct { u32 f0, f4; Task *f8; } O2;
void BattleScript_StartRuntimeLoad(O2 *o, u32 b){ u8 *s = Battle_GetContext(); s32 v = *(s8 *)(s + 0xc93c);
 *(u8 *)(s + 0xc93c) = v + 1; MI_CpuFill8(o, 0, 0x10); o->f4 = b;
 o->f8 = Task_Create(0xc, BattleScript_LoadRuntimeTask, 0x400, 0xa9); o->f8->f8 = (O*)o; }