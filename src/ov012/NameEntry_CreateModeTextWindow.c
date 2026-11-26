#include "types.h"

typedef struct { s32 z; u32 a; u32 b; } B;

extern void NameEntry_HandleModeTextWindowMessage(void);
extern u32 UiObj_Create(s32, s32, void *, void *);

u32 NameEntry_CreateModeTextWindow(u32 a, u32 b) {
    B s;
    s.a = a;
    s.b = b;
    return UiObj_Create(0, 0x88, NameEntry_HandleModeTextWindowMessage, &s);
}
