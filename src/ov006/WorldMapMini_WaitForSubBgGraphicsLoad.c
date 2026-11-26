#include "types.h"

typedef struct CB {
    u8 pad[0xc];
    void (*f)(s32);
} CB;

extern u8 *data_ov006_02136200;
extern s32 MenuGraphics_FinishResourceLoad(void *);
extern s32 MenuGraphics_FinishCharacterLoad(void *);
extern s32 MenuGraphics_FinishTilemapLoad(void *);

void WorldMapMini_WaitForSubBgGraphicsLoad(CB *a)
{
    s32 one = 1;
    for (;;) {
        if (MenuGraphics_FinishResourceLoad(data_ov006_02136200 + 0x448) != 0
            && MenuGraphics_FinishCharacterLoad(data_ov006_02136200 + 0x46c) != 0
            && MenuGraphics_FinishTilemapLoad(data_ov006_02136200 + 0x490) != 0
            && MenuGraphics_FinishTilemapLoad(data_ov006_02136200 + 0x4b8) != 0
            && MenuGraphics_FinishTilemapLoad(data_ov006_02136200 + 0x4e0) != 0
            && MenuGraphics_FinishTilemapLoad(data_ov006_02136200 + 0x508) != 0) {
            return;
        }
        a->f(one);
    }
}
