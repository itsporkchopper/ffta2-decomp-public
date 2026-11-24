#include "types.h"
typedef struct {
    u8 p[5];
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 f3 : 1;
    u8 f4 : 1;
    u8 f5 : 1;
    u8 f6 : 1;
} C;
extern C *func_020cb344(u32 id);
extern u8 *func_020f4b70(u32 id);
extern s32 SaveData_GetFlag(u32 v);
extern s32 func_020f4b98(u32 id);
s32 func_020f4d04(u32 id)
{
    C *c;
    u8 *p;
    if (id >= 0x80) return 0;
    c = func_020cb344(id);
    p = func_020f4b70(id);
    if (p == 0) return 0;
    if (SaveData_GetFlag((u16)(id + 0x204)) != 0) {
        if (c->f6 != 0) return 3;
    }
    if (p[0] != 0) return 1;
    if (func_020f4b98(id) != 1) return 0;
    return 2;
}
