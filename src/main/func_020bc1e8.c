#include "types.h"
extern u32 func_020b4e18(u8 *o, u32 m);
extern u32 func_020b6140(u8 *o, u32 k);
static inline BOOL z(u8 *o) {
    return func_020b4e18(o, 6) == 0;
}
static inline BOOL has(u8 *o, u32 m) {
    return (func_020b4e18(o, 8) & m) != 0;
}
BOOL func_020bc1e8(u8 *o) {
    if (z(o) || has(o, 0x20)) return 0;
    return func_020b6140(o, 0x8e) != 0;
}
