#include "types.h"

extern void func_0202952c(void *self, s32 msg);
extern void func_02028d70(void *self, s32 msg);
extern void func_02029880(void *self, s32 msg);
extern void func_02029cb0(void *self, s32 msg);

typedef struct { u8 pad[0x9e]; u8 mode; } M;
typedef struct { u8 pad[0xe0]; M *m; } S;

void func_02028b74(S *self, s32 msg)
{
    switch (self->m->mode) {
    case 0:
        func_0202952c(self, msg);
        break;
    case 1:
        func_02028d70(self, msg);
        break;
    case 2:
        func_02029880(self, msg);
        break;
    case 3:
        func_02029cb0(self, msg);
        break;
    }
}
