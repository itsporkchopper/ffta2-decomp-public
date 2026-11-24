#include "types.h"
typedef struct { u32 pad : 8; u32 f : 1; } B;
extern B *func_020bca7c(void);
extern u8 *Battle_GetContext(void);
extern void func_020f649c(void);
extern void func_020f5e20(u32);
extern void func_020d0c78(u32, u32);
extern s32 func_020d0c50(u32);
extern void func_020fbd34(void *);
static inline BOOL fl(void) { return (*(volatile u32 *)(Battle_GetContext() + 0xc000 + 0x930) & 8) != 0; }
void func_020ec72c(u8 a)
{
    s32 v;
    if (func_020bca7c()->f) return;
    func_020bca7c()->f = a;
    if (fl()) func_020f649c();
    func_020f5e20(0);
    func_020d0c78(0x171, 0);
    v = func_020d0c50(0x192) + 1;
    if (v > 0x64) v = 0x64;
    func_020d0c78(0x192, (u8)v);
    func_020fbd34(Battle_GetContext() + 0xc400 + 0x328);
}
