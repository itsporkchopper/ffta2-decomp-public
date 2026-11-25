#include "types.h"

typedef struct {
    u8 pad[0x8c];
    s32 f8c_0 : 1;
    s32 f8c_1 : 1;
    u8 pad2[0x1f4 - 0x90];
    void *c;
} O;

extern void Sound_PlayMenuEffect(u32);
extern void NameEntry_CommitText(void *);
extern void func_ov012_021363e0(O *);

void NameEntry_TryCommitText(O *o)
{
    if (o->f8c_1 == 0) {
        Sound_PlayMenuEffect(10);
        return;
    }
    Sound_PlayMenuEffect(1);
    NameEntry_CommitText(o->c);
    func_ov012_021363e0(o);
}
