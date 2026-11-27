#include "types.h"

typedef struct { u8 pad[4]; s32 f4; } T;
extern s32 UiWindow_CreateMessageRequest(s32);
extern void UiWindow_OpenRequest(void);

s32 UiWindow_CreateAndOpenMessageRequest(T *t)
{
    s32 r = UiWindow_CreateMessageRequest(t->f4);
    UiWindow_OpenRequest();
    return r;
}
