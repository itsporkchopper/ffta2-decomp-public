#include "types.h"

typedef struct CB {
    u8 pad[0xc];
    void (*f)(s32);
} CB;

extern u16 data_ov006_02136100;
extern void WorldMapMini_Initialize(CB *);
extern void WorldMapMini_HandleCursorInput(void);
extern void WorldMapMini_UpdateAreaText(s32);
extern void WorldMapMini_Cleanup(CB *);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern void Sound_PlayMenuEffect(s32);

u16 WorldMapMini_Run(CB *a)
{
    u32 r;
    WorldMapMini_Initialize(a);
    for (;;) {
        r = Pad_GetPressed();
        if (Touch_GetFlags() & 2) {
            if (UiTextPanel_GetTouchStateById(0x80) == 3) r = 2;
        }
        if (r & 2) {
            Sound_PlayMenuEffect(4);
            break;
        }
        WorldMapMini_HandleCursorInput();
        WorldMapMini_UpdateAreaText(1);
        a->f(1);
    }
    WorldMapMini_Cleanup(a);
    return data_ov006_02136100;
}
