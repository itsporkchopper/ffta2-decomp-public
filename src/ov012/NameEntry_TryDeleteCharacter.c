#include "types.h"

typedef struct {
    u8 pad[0x8c];
    s32 f8c_0 : 1;
    s32 f8c_1 : 1;
    u8 pad2[0x1f4 - 0x90];
    void *c;
} O;

extern void Sound_PlayMenuEffect(u32);
extern void NameEntry_DeleteCharacter(void *);
extern void NameEntry_RefreshActionAvailability(O *);

void NameEntry_TryDeleteCharacter(O *o)
{
    if (o->c == 0) return;
    if (o->f8c_0 == 0) {
        Sound_PlayMenuEffect(10);
        return;
    }
    Sound_PlayMenuEffect(4);
    NameEntry_DeleteCharacter(o->c);
    NameEntry_RefreshActionAvailability(o);
}
