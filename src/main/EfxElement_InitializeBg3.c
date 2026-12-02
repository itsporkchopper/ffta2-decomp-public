#include "types.h"

typedef struct EfxBg3ResourceView { u8 pad[0x10]; u32 widthPixels; u32 heightPixels; u16 screenFormatCode; } EfxBg3ResourceView;
#include "efx_element.h"
extern void EfxElement_EvaluateBg3Curves(EfxBg3Element *element);
extern void EfxElement_QueueBg3ResourceUploads(void *bg3Resource);

s32 EfxElement_InitializeBg3(EfxBg3Element *element, struct EfxNode *node, s32 emissionInputFx12)
{
    EfxBg3ElementResource *elementResource;
    EfxBg3ResourceView *bg3Resource;
    vu16 *bg3Control = (vu16 *)0x0400000e;
    if (EfxElement_InitializeCommonState(&element->base, node, emissionInputFx12) == 0) return 0;
    elementResource = (EfxBg3ElementResource *)element->base.elementResource;
    element->blendCoefficientA = 0;
    element->blendCoefficientB = 0;
    EfxElement_EvaluateBg3Curves(element);
    bg3Resource = (EfxBg3ResourceView *)elementResource->bg3Resource;
    if (bg3Resource == 0) return 0;
    if (bg3Resource->screenFormatCode == 8) {
        if (bg3Resource->widthPixels == 0x80 && bg3Resource->heightPixels == 0x80) {
            *bg3Control = (*bg3Control & 0x43) | 0x80;
        } else if (bg3Resource->widthPixels == 0x100 && bg3Resource->heightPixels == 0x100) {
            *bg3Control = (*bg3Control & 0x43) | 0x80 | 0x4000;
        }
    } else {
        *bg3Control = (*bg3Control & 0x43) | 0x84;
    }
    EfxElement_QueueBg3ResourceUploads(elementResource->bg3Resource);
    *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & ~0x1f00) | 0x1b00;
    return 1;
}
