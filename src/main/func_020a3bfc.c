#include "types.h"
extern s32 func_02020000(s32);
s32 func_020a3bfc(s32 *o) {
    if (o == 0 || *o == 0) {
        return 1;
    }
    return func_02020000(*o);
}
