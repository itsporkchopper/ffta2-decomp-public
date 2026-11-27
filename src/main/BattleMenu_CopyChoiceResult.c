#include "types.h"

typedef struct { u32 a, b, c, d; } V4;
extern V4 data_0213110c;

void BattleMenu_CopyChoiceResult(V4 *p)
{
    if (p) {
        *p = data_0213110c;
    }
}
