#include "types.h"

typedef struct { u8 b0; u8 b1; } S;

extern S *func_020894a8(void);
extern s32 func_0208f200(void);
extern s32 func_02023f40(void);

s32 func_02088ac0(void)
{
    if (func_020894a8()->b1 != 0) {
        if (func_0208f200() != 0) {
            if (func_02023f40() == 2) {
                return 1;
            }
        }
        return 0;
    }
    return func_0208f200();
}
