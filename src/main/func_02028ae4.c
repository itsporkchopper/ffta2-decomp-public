#include "types.h"

extern void func_020294e4(void *self, s32 msg);
extern void func_02028d28(void *self, s32 msg);
extern void func_02029838(void *self, s32 msg);
extern void func_02029c68(void *self, s32 msg);

typedef struct { u8 pad[0x9e]; u8 mode; } M;
typedef struct { u8 pad[0xe0]; M *resource; } S;

void func_02028ae4(S *transform, s32 positionOut)
{
    switch (transform->resource->mode) {
    case 0:
        func_020294e4(transform, positionOut);
        break;
    case 1:
        func_02028d28(transform, positionOut);
        break;
    case 2:
        func_02029838(transform, positionOut);
        break;
    case 3:
        func_02029c68(transform, positionOut);
        break;
    }
}
