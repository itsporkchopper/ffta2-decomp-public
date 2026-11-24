#include "types.h"
extern u32 func_020b57b0();
extern u32 func_020b5860();
extern u32 func_020b58a8();
extern u32 func_020b58bc();
extern u32 func_020b596c();
u32 Unit_ResolveSelector(u32 a)
{
    if (a >= 0xf8) return func_020b57b0();
    if (a >= 0xc0) return func_020b5860();
    if (a >= 0x80) return func_020b58a8((u8)(a - 0x80) + 1);
    if (a >= 0x7f) return func_020b58bc();
    return func_020b596c();
}
