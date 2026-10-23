#include "types.h"
typedef struct { u8 pad[0xc93c]; s8 b; } G;
extern void func_02009594(void *a, s32 b, s32 c);
extern G *func_020672ec(void);
extern void *func_0201db30(s32 a, void *fn, s32 b, s32 c);
extern void func_02103064(void *);
void func_021031b8(void *a)
{
    u8 *o;
    func_02009594(a, 0, 0xf0);
    func_020672ec()->b++;
    o = func_0201db30(6, func_02103064, 0x400, 0xa9);
    *(void **)(o + 8) = a;
}
