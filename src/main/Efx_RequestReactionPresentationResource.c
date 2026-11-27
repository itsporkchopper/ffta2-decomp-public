#include "types.h"

extern void Efx_RequestMagicResource(u32, u32);

void Efx_RequestReactionPresentationResource(u32 a, u32 b)
{
    switch (a) {
    case 0:
        a = 0x48;
        b = 4;
        break;
    case 1:
        a = 0x50;
        b = 1;
        break;
    case 2:
        a = 0xa1;
        b = 2;
        break;
    }
    Efx_RequestMagicResource(a, b);
}
