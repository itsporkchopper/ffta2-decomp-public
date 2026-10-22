#include "types.h"

extern void func_02029508(void *self, s32 msg);
extern void func_02028d4c(void *self, s32 msg);
extern void func_0202985c(void *self, s32 msg);
extern void func_02029c8c(void *self, s32 msg);

typedef struct { u8 pad[0x9e]; u8 mode; } M;
typedef struct { u8 pad[0xe0]; M *m; } S;

void func_02028b2c(S *self, s32 msg)
{
    switch (self->m->mode) {
    case 0:
        func_02029508(self, msg);
        break;
    case 1:
        func_02028d4c(self, msg);
        break;
    case 2:
        func_0202985c(self, msg);
        break;
    case 3:
        func_02029c8c(self, msg);
        break;
    }
}
