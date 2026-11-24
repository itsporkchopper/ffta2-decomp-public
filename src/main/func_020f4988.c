#include "types.h"
typedef struct { u8 p[6]; u16 h6; u16 h8; u8 b0a; } C;
extern C *func_020cb308(u32 id);
extern u32 func_020d3a5c(void);
extern u32 SaveData_GetByteVariable(void);
s32 func_020f4988(u32 id)
{
    C *c;
    s32 ok = 0;
    if (id >= 0x80) return 0;
    c = func_020cb308(id);
    if (c->h6 != 0) {
        if (func_020d3a5c() < c->h6) return 0;
        ok = 1;
    }
    if (c->h8 != 0) {
        if (SaveData_GetByteVariable() < c->b0a) return 0;
        ok = 1;
    }
    if (ok == 0) return 2;
    return 1;
}
