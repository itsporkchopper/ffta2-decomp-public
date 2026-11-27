#include "types.h"

typedef struct {
    u32 a;
    void *o;
    u32 c;
} S;

extern u32 UiWindow_HandleBattleClearSequenceChildMessage(void *o, void *m);
extern void UiObj_Create(s32 a, s32 b, void *f, void *p);

void UiWindow_CreateBattleClearSequenceChild(void *o)
{
    S s;

    s.o = o;
    UiObj_Create(0, 0xb0, UiWindow_HandleBattleClearSequenceChildMessage, &s);
}
