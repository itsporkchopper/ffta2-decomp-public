#include "types.h"

typedef struct CB {
    u8 pad[0xc];
    void (*f)(s32);
} CB;

extern u16 data_ov006_02136100;
extern void func_ov006_02134eac(CB *);
extern void func_ov006_02135db8(void);
extern void func_ov006_0213399c(s32);
extern void func_ov006_0213593c(CB *);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern void Sound_PlayMenuEffect(s32);

u16 func_ov006_02136048(CB *a)
{
    u32 r;
    func_ov006_02134eac(a);
    for (;;) {
        r = Pad_GetPressed();
        if (Touch_GetFlags() & 2) {
            if (UiTextPanel_GetTouchStateById(0x80) == 3) r = 2;
        }
        if (r & 2) {
            Sound_PlayMenuEffect(4);
            break;
        }
        func_ov006_02135db8();
        func_ov006_0213399c(1);
        a->f(1);
    }
    func_ov006_0213593c(a);
    return data_ov006_02136100;
}
