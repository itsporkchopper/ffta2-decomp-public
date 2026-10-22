#include "types.h"

extern void func_02029550(void *self, s32 msg);
extern void func_02028d94(void *self, s32 msg);
extern void func_020298a4(void *self, s32 msg);
extern void func_02029cd4(void *self, s32 msg);

typedef struct { u8 pad[0x9e]; u8 mode; } M;
typedef struct { u8 pad[0xe0]; M *m; } S;

void func_02028bbc(S *self, s32 msg)
{
    switch (self->m->mode) {
    case 0:
        func_02029550(self, msg);
        break;
    case 1:
        func_02028d94(self, msg);
        break;
    case 2:
        func_020298a4(self, msg);
        break;
    case 3:
        func_02029cd4(self, msg);
        break;
    }
}
