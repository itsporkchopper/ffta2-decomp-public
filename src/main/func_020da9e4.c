#include "types.h"

typedef struct { u8 pad[4]; s32 f4; } T;
extern s32 UiWindow_CreateChoiceRequest(s32);
extern void func_020e5354(void);

s32 func_020da9e4(T *t)
{
    s32 r = UiWindow_CreateChoiceRequest(t->f4);
    func_020e5354();
    return r;
}
