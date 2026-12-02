#include "types.h"

typedef struct { u8 pad[6]; u8 b6; } Q;
typedef struct { Q *f0; s32 f4; } T;
typedef struct { u8 pad[0x82]; u8 b82; } R;
extern R *UiWindow_CreateResourceRequestDisplay(s32);
extern void UiWindow_OpenRequest(R *);

R *UiWindow_CreateAndOpenResourceRequestDisplay(T *t)
{
    R *resourceRequestDisplay = UiWindow_CreateResourceRequestDisplay(t->f4);
    resourceRequestDisplay->b82 = t->f0->b6;
    UiWindow_OpenRequest(resourceRequestDisplay);
    return resourceRequestDisplay;
}
