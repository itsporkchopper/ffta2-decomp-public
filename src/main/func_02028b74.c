#include "types.h"

extern void func_0202952c(void *self, s32 msg);
extern void func_02028d70(void *self, s32 msg);
extern void func_02029880(void *self, s32 msg);
extern void func_02029cb0(void *self, s32 msg);

typedef struct { u8 pad[0x9e]; u8 mode; } M;
typedef struct { u8 pad[0xe0]; M *resource; } S;

void func_02028b74(S *transform, s32 matrixOut)
{
    switch (transform->resource->mode) {
    case 0:
        func_0202952c(transform, matrixOut);
        break;
    case 1:
        func_02028d70(transform, matrixOut);
        break;
    case 2:
        func_02029880(transform, matrixOut);
        break;
    case 3:
        func_02029cb0(transform, matrixOut);
        break;
    }
}
