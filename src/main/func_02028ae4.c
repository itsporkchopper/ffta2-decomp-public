#include "types.h"

extern void func_020294e4(void *self, s32 msg);
extern void func_02028d28(void *self, s32 msg);
extern void func_02029838(void *self, s32 msg);
extern void func_02029c68(void *self, s32 msg);

typedef struct { u8 pad[0x9e]; u8 mode; } M;
typedef struct { u8 pad[0xe0]; M *m; } S;

void func_02028ae4(S *self, s32 msg)
{
    switch (self->m->mode) {
    case 0:
        func_020294e4(self, msg);
        break;
    case 1:
        func_02028d28(self, msg);
        break;
    case 2:
        func_02029838(self, msg);
        break;
    case 3:
        func_02029c68(self, msg);
        break;
    }
}
