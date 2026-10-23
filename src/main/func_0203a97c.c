#include "types.h"
typedef struct { u8 pad[0x210]; s32 f210; u8 pad2[0xb0]; u8 **f2c4; } S;
extern void func_0203a838(void *, const char *, char *);
void func_0203a97c(S *o, const char *fmt, ...) {
    char *ap = (char *)((u32)&fmt & ~3) + 4;
    func_0203a838(o, fmt, (char *)&ap);
    o->f210 = *(s32 *)((u8 *)o->f2c4 + 0xc);
}
