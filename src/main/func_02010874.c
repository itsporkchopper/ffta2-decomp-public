#include "types.h"
extern BOOL func_02010904(void);
extern u32 func_02010898(void);
u32 func_02010874(void) {
    u32 r = 0;
    if (func_02010904() != 0) {
        r = func_02010898();
    }
    return r;
}
