#include "types.h"

typedef struct { u8 pad[4]; s32 f4; } T;
extern s32 UiWindow_CreateChoiceRequest(s32);
extern void UiWindow_OpenRequest(void);

s32 UiWindow_CreateAndOpenChoiceRequest(T *t)
{
    s32 r = UiWindow_CreateChoiceRequest(t->f4);
    UiWindow_OpenRequest();
    return r;
}
