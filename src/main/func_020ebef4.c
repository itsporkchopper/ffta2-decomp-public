#include "types.h"
typedef struct { u32 f0, f4; void *f8; u32 fc; } O;
typedef struct { u8 pad[8]; O *f8; } Task;
extern u8 *func_020672ec(void);
extern void func_02009594(void *, u32, u32);
extern Task *func_0201db30(u32, void *, u32, u32);
extern void func_020ebeac(void);
typedef struct { u32 f0, f4; Task *f8; } O2;
void func_020ebef4(O2 *o, u32 b){ u8 *s = func_020672ec(); s32 v = *(s8 *)(s + 0xc93c);
 *(u8 *)(s + 0xc93c) = v + 1; func_02009594(o, 0, 0x10); o->f4 = b;
 o->f8 = func_0201db30(0xc, func_020ebeac, 0x400, 0xa9); o->f8->f8 = (O*)o; }