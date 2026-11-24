#include "types.h"

extern void func_02029550(void *self, s32 msg);
extern void func_02028d94(void *self, s32 msg);
extern void func_020298a4(void *self, s32 msg);
extern void func_02029cd4(void *self, s32 msg);

typedef struct { u8 pad[0x9e]; u8 mode; } M;
typedef struct { u8 pad[0xe0]; M *resource; } S;

void func_02028bbc(S *transform, s32 matrixOut)
{
    switch (transform->resource->mode) {
    case 0:
        func_02029550(transform, matrixOut);
        break;
    case 1:
        func_02028d94(transform, matrixOut);
        break;
    case 2:
        func_020298a4(transform, matrixOut);
        break;
    case 3:
        func_02029cd4(transform, matrixOut);
        break;
    }
}
