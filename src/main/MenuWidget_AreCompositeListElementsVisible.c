#include "types.h"

typedef struct { u32 f0; u32 f4; } H;
extern H data_02132400;

s32 MenuWidget_AreCompositeListElementsVisible(void)
{
    switch (data_02132400.f4) { default: return 0; case 0: return 1; }
}
