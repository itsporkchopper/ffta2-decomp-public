#include "types.h"
extern u32 func_020b4e18(u32 o, u32 m);
extern u32 func_020b5980(u32 o, u32 k);
static inline BOOL has(u32 o, u32 m) {
    return (func_020b4e18(o, 8) & m) != 0;
}
BOOL func_020bb2e8(u32 o) {
    if (has(o, 0x100)) return 0;
    switch (func_020b5980(o, 1)) { default: return 0; case 0: return 1; }
}
