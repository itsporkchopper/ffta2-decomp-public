#include "types.h"
typedef struct { s32 f0; s32 f4; u8 f8; u8 f9; u8 fa; u8 fb; } O;
typedef struct { s32 f0; s32 f4; u8 f8; u8 f9; u8 fa; u8 fb; u8 fc; u8 fd; u8 fe; u8 ff; s32 f10; s32 f14; } E;
extern s32 Language_GetResourceCode(void);
extern void OS_SPrintf(void *, const char *, ...);
extern E *func_020a3ce8(void *, s32);
extern const char gMenuDslLocalizedPathFmt[];
s32 func_020a477c(O *o) {
    u8 buf[0x80];
    E *e;
    OS_SPrintf(buf, gMenuDslLocalizedPathFmt, Language_GetResourceCode(), o->f4);
    e = func_020a3ce8(buf, o->f8 == 2 ? 3 : 6);
    e->fa = 2;
    e->f10 = o->f8;
    e->f10 = o->f0;
    e->fd = o->f9;
    e->fe = o->fa;
    e->ff = o->fb;
    if (e->fd != 0 || e->fe != 0 || e->ff != 0) {
        e->fa = 4;
    }
    return e->f4;
}
