#include "types.h"

typedef struct {
    u32 a, b;
} E;
extern E data_0212604c[];

E *func_0201eec0(u32 n)
{
    if (n > 0x10) {
        n = 0x10;
    }
    return &data_0212604c[n];
}
