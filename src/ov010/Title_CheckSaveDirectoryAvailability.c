#include "types.h"

typedef struct {
    u8 pad[0xdc];
} E;

extern s32 func_0210d52c(void *a, void *b, void *c);
extern s32 func_0210d550(void *a);
extern s32 func_0210d59c(void *a, u32 b);
extern s32 func_0210d674(void *a, u32 b);

u32 Title_CheckSaveDirectoryAvailability(void *a, void *b)
{
    E buf[2];
    E *e;
    s32 x, y;
    u32 r;

    if (func_0210d52c(a, buf, b) == 1) {
        return 1;
    }
    e = &buf[func_0210d550(buf)];
    if (func_0210d59c(e, 0) == 0) {
        return 1;
    }
    x = func_0210d674(e, 0);
    y = func_0210d674(e, 1);
    r = 1;
    if (x >= 0) {
        r = 0;
    }
    if (y >= 0) {
        r = 0;
    }
    return r;
}
